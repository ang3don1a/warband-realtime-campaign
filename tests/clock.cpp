#include "../src/clock.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace realtime;
    constexpr Keys space{.space = true};
    constexpr Keys ctrl{.ctrl = true};
    constexpr Keys fast{.space = true, .ctrl = true};
    Clock c;
    assert(c.Input(space, true) && c.paused);
    assert(!c.Input(space, true) && c.paused);
    assert(!c.NeedsTick(Window::Inventory, false));
    assert(!c.Input({}, true));
    assert(c.Input(space, true) && !c.paused);
    c.Input({}, false);
    assert(!c.Input(space, false));
    assert(!c.Input(space, true) && !c.paused);

    Clock chord;
    assert(!chord.Input(fast, true));
    assert(!chord.Input(fast, true));
    assert(!chord.Input(space, true) && !chord.paused);
    assert(!chord.Input({}, true));
    assert(chord.Input(space, true) && chord.paused);
    assert(!chord.Input({}, true));
    assert(!chord.Input(fast, true) && chord.paused);
    assert(!chord.Input(ctrl, true));
    assert(!chord.Input({}, true) && chord.paused);
    assert(chord.Input(space, true) && !chord.paused);

    assert(MapDelta(0.125f, Window::Map, fast, false) == 1.25f);
    assert(MapDelta(0.125f, Window::Map, fast, true) == 0.125f);
    assert(MapDelta(0.125f, Window::Map, ctrl, false) == 0.125f);
    assert(MapDelta(0.125f, Window::Map, space, false) == 0.125f);
    assert(MapDelta(0.125f, Window::Inventory, fast, false) == 0.125f);
    assert(MapDelta(0.125f, Window::Tactical, fast, false) == 0.125f);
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
