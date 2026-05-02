#include "vex.h"

using namespace vex;

extern motor Outake;
extern controller controller_1;
extern std::string Team;
extern bool Auton;
extern bool AutonOutake;

void outake() {
    while (true) {
        if (Auton && AutonOutake) {
            Outake.spin(forward, 12.0, voltageUnits::volt);
        } else if (controller_1.ButtonL2.pressing()) {
            Outake.spin(forward, 12.0, voltageUnits::volt);
        } else {
            Outake.stop();
        }
        wait(5, msec);
    }
}
