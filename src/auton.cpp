#include "vex.h"

using namespace vex;

extern motor Intake;
extern motor Outake;
extern std::string Team;
extern bool Auton;
extern bool AutonOutake;

extern void drivePID(double targetInches);
extern void rotatePID(double targetAngleDegrees);
extern void outake();

void autonRoutine() {
    Auton = true;
    drivePID(24); // Drive forward 24 inches
    rotatePID(90); // Rotate 90 degrees to the right
    drivePID(36); // Drive forward 36 inches
    
    Auton = false;
}
