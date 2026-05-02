#include "vex.h"

using namespace vex;

extern void movement();
extern void intake();
extern void outake();
extern void wing();
extern void scraper();
extern void autonRoutine();
extern void initializeRandomSeed();
extern void autonSelection();

extern motor Intake, Outake;
extern motor_group leftDrive, rightDrive;
extern controller controller_1;
extern digital_out WingPiston, ScraperPiston, MiddlePiston;
extern std::string Team;
extern bool Wing, Scraper, Middle, Auton;

thread movementThread;
thread intakeThread;
thread outakeThread;
thread wingThread;
thread scraperThread;
thread middleThread;
thread autonSelectionThread;

void driver() {
    intakeThread = thread(intake);
    outakeThread = thread(outake);
    wingThread = thread(wing);
    scraperThread = thread(scraper);
    middleThread = thread(middle);
    movement();
}

int main() {
    rightDrive.setVelocity(100, percent);
    leftDrive.setVelocity(100, percent);
    Intake.setVelocity(100, percent);
    Outake.setVelocity(100, percent);
    
    competition Competition = competition();
    Competition.drivercontrol(driver);
    Competition.autonomous(autonRoutine);
    
    while (true) {
        wait(100, msec);
    }
}