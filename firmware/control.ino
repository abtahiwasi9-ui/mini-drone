// Copyright (c) 2023 Oleg Kalachev <okalachev@gmail.com>
// Repository: https://github.com/okalachev/flix

// Flight control

#include "vector.h"
#include "quaternion.h"
#include "pid.h"
#include "filter.h"
#include "util.h"

const int RAW = 0, ACRO = 1, STAB = 2, AUTO = 3; // flight modes
int mode = STAB;
bool armed = false;

Quaternion attitudeTarget;
Vector ratesTarget;
Vector ratesExtra; // feedforward rates
Vector torqueTarget; // 0 - no torque, 1 - maximum torque
float thrustTarget;

PID rollRatePID(0.05, 0.2, 0.001, 0.3, 0.2);
PID pitchRatePID(0.05, 0.2, 0.001, 0.3, 0.2);
PID yawRatePID(0.3, 0, 0, 0.3);
PID rollPID(6);
PID pitchPID(6);
PID yawPID(3);
Vector maxRate(radians(360), radians(360), radians(360));
float tiltMax = radians(30);
float landSpeed = 0.5; // how fast to sink when the stick is released in flight, m/s (0 - feature disabled)
int flightModes[] = {STAB, STAB, STAB}; // map for rc mode switch

extern Vector acc;
extern float dt;
extern const int MOT_RL, MOT_RR, MOT_FR, MOT_FL;
extern float controlRoll, controlPitch, controlThrottle, controlYaw, controlMode;

void control() {
	interpretControls();
	softLanding();
	failsafe();
	controlAttitude();
	controlRates();
	controlTorque();
}

void interpretControls() {
	if (controlMode < 0.25) mode = flightModes[0];
	else if (controlMode <= 0.75) mode = flightModes[1];
	else if (controlMode > 0.75) mode = flightModes[2];

	if (mode == AUTO) return; // pilot is not effective in AUTO mode

	if (controlThrottle < 0.05 && controlYaw > 0.95) armed = true; // arm gesture
	if (controlThrottle < 0.05 && controlYaw < -0.95) armed = false; // disarm gesture

	if (abs(controlYaw) < 0.1) controlYaw = 0; // yaw dead zone

	thrustTarget = controlThrottle;

	if (mode == STAB) {
		float yawTarget = attitudeTarget.getYaw();
		if (!armed || invalid(yawTarget) || controlYaw != 0) yawTarget = attitude.getYaw(); // reset yaw target
		attitudeTarget = Quaternion::fromEuler(Vector(controlRoll * tiltMax, controlPitch * tiltMax, yawTarget));
		ratesExtra = Vector(0, 0, -controlYaw * maxRate.z); // positive yaw stick means clockwise rotation in FLU
	}

	if (mode == ACRO) {
		attitudeTarget.invalidate(); // skip attitude control
		ratesTarget.x = controlRoll * maxRate.x;
		ratesTarget.y = controlPitch * maxRate.y;
		ratesTarget.z = -controlYaw * maxRate.z; // positive yaw stick means clockwise rotation in FLU
	}

	if (mode == RAW) { // direct torque control
		attitudeTarget.invalidate(); // skip attitude control
		ratesTarget.invalidate(); // skip rate control
		torqueTarget = Vector(controlRoll, controlPitch, -controlYaw) * 0.1;
	}
}

// Sink gently instead of falling when the throttle stick is released in flight.
// Hover power is measured in flight: the accelerometer shows thrust relative to weight.
// The sink speed is a short-term estimate from the accelerometer, there is no height sensor.
// Disarming (left stick fully left at zero throttle) still stops the motors immediately.
void softLanding() {
	static bool flying = false, touchdown = false;
	static float accZ = 1, thrustLag = 0; // both smoothed equally, so they can be compared
	static float hoverThrust = 0, speed = 0, landingTime = 0, contactTime = 0, output = 0;

	float k = constrain(dt / 0.1f, 0.0f, 1.0f);
	accZ += k * (acc.z / ONE_G - accZ);

	if (!armed || landSpeed <= 0) {
		flying = false;
		return;
	}
	if (mode != STAB) return;

	if (!flying) {
		if (controlThrottle < 0.25) return; // not taking off
		flying = true;
		touchdown = false;
		hoverThrust = thrustLag = speed = landingTime = contactTime = output = 0;
	}

	// Estimate vertical speed, slowly forgetting the errors
	speed += (acc.z - ONE_G) * dt - speed * dt / (landingTime > 0 ? 3.0f : 1.0f);

	// Power for sinking at the wanted speed. Always below hover power and decreasing, so it always comes down
	if (!touchdown) {
		float power = constrain(1 - 0.35f * (landSpeed + speed), 0.75f, 0.97f);
		output = hoverThrust * power * (1 - 0.05f * landingTime);
	}

	if (controlThrottle >= output) { // the pilot is flying
		thrustLag += k * (controlThrottle - thrustLag);
		hoverThrust += constrain(dt / 0.3f, 0.0f, 1.0f) * (thrustLag / constrain(accZ, 0.5f, 2.0f) - hoverThrust);
		hoverThrust = constrain(hoverThrust, 0.0f, 0.8f);
		landingTime = contactTime = 0;
		touchdown = false;
		return;
	}

	landingTime += dt;
	thrustLag += k * (output - thrustLag);

	Vector up = Quaternion::rotateVector(Vector(0, 0, 1), attitude);
	if (up.z < cos(radians(50))) { // tipped over, stop pushing
		flying = false;
		return;
	}

	// Touchdown: a bump, or the ground is carrying part of the weight
	if (landingTime > 0.3f) {
		if (accZ > 1.15f) touchdown = true;
		if (accZ - thrustLag / hoverThrust > 0.12f) contactTime += dt; else contactTime = 0;
		if (contactTime > 0.15f || landingTime > 8) touchdown = true;
	}

	if (touchdown) {
		output -= 0.6f * dt; // spin down to idle
		if (output < 0.1f) {
			flying = false;
			return;
		}
	}
	thrustTarget = output;
}

void controlAttitude() {
	if (!armed || attitudeTarget.invalid() || thrustTarget < 0.1) return; // skip attitude control

	const Vector up(0, 0, 1);
	Vector upActual = Quaternion::rotateVector(up, attitude);
	Vector upTarget = Quaternion::rotateVector(up, attitudeTarget);

	Vector error = Vector::rotationVectorBetween(upTarget, upActual);

	ratesTarget.x = rollPID.update(error.x) + ratesExtra.x;
	ratesTarget.y = pitchPID.update(error.y) + ratesExtra.y;

	float yawError = wrapAngle(attitudeTarget.getYaw() - attitude.getYaw());
	ratesTarget.z = yawPID.update(yawError) + ratesExtra.z;
}


void controlRates() {
	if (!armed || ratesTarget.invalid() || thrustTarget < 0.1) return; // skip rates control

	Vector error = ratesTarget - rates;

	// Calculate desired torque, where 0 - no torque, 1 - maximum possible torque
	torqueTarget.x = rollRatePID.update(error.x);
	torqueTarget.y = pitchRatePID.update(error.y);
	torqueTarget.z = yawRatePID.update(error.z);
}

void controlTorque() {
	if (!torqueTarget.valid()) return; // skip torque control

	if (!armed) {
		for (float& m : motors) m = 0; // stop motors if disarmed
		return;
	}

	if (thrustTarget < 0.1) {
		for (float& m : motors) m = 0.1; // idle thrust
		return;
	}

	// Yaw signs are flipped from standard Flix: on this drone FL and RR spin counterclockwise, FR and RL clockwise
	motors[MOT_FL] = thrustTarget + torqueTarget.x - torqueTarget.y - torqueTarget.z;
	motors[MOT_FR] = thrustTarget - torqueTarget.x - torqueTarget.y + torqueTarget.z;
	motors[MOT_RL] = thrustTarget + torqueTarget.x + torqueTarget.y + torqueTarget.z;
	motors[MOT_RR] = thrustTarget - torqueTarget.x + torqueTarget.y - torqueTarget.z;

	desaturate(); // prioritize angle control over thrust control
}

void desaturate() {
	float max_ = -INFINITY, min_ = INFINITY;
	float correction = 0;

	// Find maximum and minimum thrust
	for (float m : motors) {
		if (m > max_) max_ = m;
		if (m < min_) min_ = m;
	}

	if (max_ > 1) { // thrust is above maximum
		correction = max_ - 1;
	} else if (min_ < 0) { // thrust is below minimum
		correction = min_;
	}

	for (float& m : motors) {
		m -= correction;
	}
}

const char* getModeName() {
	switch (mode) {
		case RAW: return "RAW";
		case ACRO: return "ACRO";
		case STAB: return "STAB";
		case AUTO: return "AUTO";
		default: return "UNKNOWN";
	}
}
