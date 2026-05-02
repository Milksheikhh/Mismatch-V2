#include "vex.h"

using namespace vex;

// Brain
brain Brain;

// Controller
controller controller_1(primary);

// Drive motors
motor L1(PORT7, ratio6_1, false);
motor L2(PORT20, ratio6_1, false);
motor L3(PORT18, ratio6_1, false);
motor R1(PORT4, ratio6_1, false);
motor R2(PORT11, ratio6_1, false);
motor R3(PORT14, ratio6_1, false);
motor_group rightDrive(R1, R2, R3)
motor_group leftDrive(L1, L2, L3)

// Pneumatics
digital_out WingPiston(Brain.ThreeWirePort.H);
digital_out ScraperPiston(Brain.ThreeWirePort.G);
digital_out MiddlePiston(Brain.ThreeWirePort.F);

// Intake/Outake
motor Intake(PORT13, ratio6_1, false);
motor Outake(PORT10, ratio6_1, true);

// Global variables
std::string Team = "blue";
bool Wing = false;
bool Scraper = false;
bool Middle = false;
bool Auton = false;
bool AutonOutake = false;