#include "vex.h"

using namespace vex;

extern motor L1, L2, L3, R1, R2, R3;
extern motor_group leftDrive, rightDrive;
extern controller controller_1;

void movement() {
    double leftSpeed = 0;
    double rightSpeed = 0;
    
    while (true) {
        rightSpeed = (controller_1.Axis3.position() - controller_1.Axis1.position()) / 8.3;
        leftSpeed = (-controller_1.Axis1.position() - controller_1.Axis3.position()) / 8.3;
        
        L1.spin(forward, leftSpeed, voltageUnits::volt);
        L2.spin(forward, leftSpeed, voltageUnits::volt);
        L3.spin(forward, leftSpeed, voltageUnits::volt);
        R1.spin(forward, rightSpeed, voltageUnits::volt);
        R2.spin(forward, rightSpeed, voltageUnits::volt);
        R3.spin(forward, rightSpeed, voltageUnits::volt);
        
        wait(5, msec);
    }
}

void drivePID(double targetInches) {
    // Start with these; tweak slightly if needed 
    double kP = 0.40;
    double kI = 0.0;
    double kD = 0.22;

    double targetDegrees = (targetInches / WHEEL_CIRCUMFERENCE) * 360.0;

    leftDrive.resetPosition();
    rightDrive.resetPosition();

    double error = 0;
    double prevError = 0;
    double derivative = 0;
    double integral = 0;

    while (true) {
        double leftPos = leftDrive.position(degrees);
        double rightPos = rightDrive.position(degrees);
        double avgPos = (leftPos + rightPos) / 2.0;

        error = targetDegrees - avgPos;
        derivative = error - prevError;
        integral += error;

        double power = (error * kP) + (derivative * kD) + (integral * kI);

        // Clamp power so it doesn't go crazy
        if (power > 12) power = 12;
        if (power < -12) power = -12;

        leftDrive.spin(fwd, power, voltageUnits::volt);
        rightDrive.spin(fwd, power, voltageUnits::volt);

        prevError = error;

        if (fabs(error) < 8) break; // close enough
        wait(20, msec);
    }

    leftDrive.stop(brake);
    rightDrive.stop(brake);
}

void rotatePID(double targetDegrees) {
    // PID constants (starting point)
    double kP = 0.55;
    double kI = 0.0;
    double kD = 0.28;

    leftDrive.resetPosition();
    rightDrive.resetPosition();

    double error = 0;
    double prevError = 0;
    double derivative = 0;
    double integral = 0;

    while (true) {
        double leftPos = leftDrive.position(degrees);
        double rightPos = rightDrive.position(degrees);

        // Turning in place: difference between sides
        double turnPos = (leftPos - rightPos) / 2.0;

        error = targetDegrees - turnPos;
        derivative = error - prevError;
        integral += error;

        double power = (error * kP) + (derivative * kD) + (integral * kI);

        // Clamp power
        if (power > 12) power = 12;
        if (power < -12) power = -12;

        // Opposite directions for turning
        leftDrive.spin(fwd, power, voltageUnits::volt);
        rightDrive.spin(reverse, power, voltageUnits::volt);

        prevError = error;

        // Exit condition — tune this threshold
        if (fabs(error) < 3) break;

        wait(20, msec);
    }

    leftDrive.stop(brake);
    rightDrive.stop(brake);
}
