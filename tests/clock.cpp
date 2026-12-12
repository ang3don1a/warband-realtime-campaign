#include "../src/clock.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace realtime;
    Clock c;
    assert(c.Input(true, true) && c.paused);
    assert(!c.Input(true, true) && c.paused);
    assert(!c.NeedsTick(Window::Inventory, false));
    assert(!c.Input(false, true));
    assert(c.Input(true, true) && !c.paused);
    c.Input(false, false);
    assert(!c.Input(true, false));
    assert(!c.Input(true, true) && !c.paused);
    assert(!c.NeedsTick(Window::Map, false));
    assert(!c.NeedsTick(Window::Inventory, true));
    assert(c.NeedsTick(Window::Inventory, false));
    assert(RunsClock(Window::Party, true, false));
    assert(!RunsClock(Window::Tactical, true, false));
    assert(!RunsClock(Window::Notes, true, true));
    assert(!RunsClock(Window::Character, false, false));
    assert(!RunsClock(Window::Escape, true, false));
    assert(!RunsClock(Window::LoadSave, true, false));
    assert(!RunsClock(Window::Initial, true, false));
    assert(!RunsClock(Window::Options, true, false));
    std::puts("clock checks passed");
}
