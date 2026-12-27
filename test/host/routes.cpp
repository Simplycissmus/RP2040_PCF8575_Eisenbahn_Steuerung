#include "RouteGate.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include <iostream>
#include <cassert>

int main() {
    RouteGate gate;
    assert(!gate.accept(0, false, true));      // held during reset
    assert(!gate.accept(100, true, false));    // release arms
    assert(!gate.accept(110, false, false));   // ambiguous combination
    assert(!gate.accept(120, false, true));    // still held
    assert(!gate.accept(130, true, false));
    assert(gate.accept(140, false, true));
    assert(!gate.accept(500, true, false));
    assert(!gate.accept(510, false, true));    // no pulse extension
    assert(!gate.accept(1390, false, true));   // no delayed execution
    assert(!gate.accept(1391, true, false));
    assert(gate.accept(1392, false, true));
    assert(!gate.accept(UINT32_MAX-100, true, false));
    assert(gate.accept(UINT32_MAX-90, false, true));
    assert(!gate.accept(30, true, false));
    assert(!gate.accept(40, false, true));
    assert(!gate.accept(1200, true, false));
    assert(gate.accept(1201, false, true));

    Weichensteuerung turnouts;
    Haltepunktsteuerung stops;
    StateManager controller(turnouts, stops);
    const char* modes[] = {"C","D","D1","D2","D3","D4"};
    auto& pins = PinConfig::pins;
    std::cout << "// Generated from the S3 state machine by test/routes.sh\nconst ROUTES = {\n" << std::boolalpha;
    for (int i=0; i<6; ++i) {
        if (i) {
            stops.setHaltepunktLED(3, true);
            assert(stops.getHaltepunktStatus().endsWith(i==1 ? "10100110001" : "01100100001"));
        }
        controller.setState(static_cast<SystemState>(i));
        assert(pins.at("L_3A") == false);
        for (int k=0; k<6; ++k) assert(pins.at(std::string("L_")+modes[k]) == (i==k));
        std::cout << "  " << modes[i] << ": {turnouts: [";
        for (int j=1; j<=7; ++j) {
            const auto w = "R_W"+std::to_string(j);
            assert(pins.at(w+"↑") != pins.at(w+"→"));
            std::cout << (j==1?"":", ") << pins.at(w+"↑");
        }
        std::cout << "], stops: [";
        for (int j=1; j<=11; ++j)
            std::cout << (j==1?"":", ") << pins.at("L_"+std::to_string(j)+"A");
        std::cout << "], relays: [" << pins.at("RL1") << ", " << pins.at("RL2") << "]},\n";
        tick += 999;
        turnouts.update();
        for (int j=1; j<=7; ++j) {
            const auto w = "R_W"+std::to_string(j);
            assert(pins.at(w+"↑") != pins.at(w+"→"));
        }
        tick++;
        turnouts.update();
        for (auto& [name, active] : pins) if (name.find("R_W")==0) assert(!active);
    }
    std::cout << "};\n";
    controller.setState(SystemState::STATE_D2);
    tick += 100;
    controller.setState(SystemState::STATE_D4);
    tick += 900;
    turnouts.update();
    assert(!pins.at("R_W2↑") && pins.at("R_W2→"));
    tick += 100;
    turnouts.update();
    assert(!pins.at("R_W2→"));
}
