#pragma once

#include "wbsdk/types.h"

namespace realtime {

using Window = wb::GameWindowType;

inline bool RunsClock(Window window, bool onMap, bool inScene) {
    if (!onMap || inScene) return false;
    switch (window) {
        case Window::Map:
        case Window::Inventory:
        case Window::Character:
        case Window::Party:
        case Window::Quests:
        case Window::Stats:
        case Window::GameLog:
        case Window::Notes:
        case Window::Menu:
        case Window::Conversation:
            return true;
        default:
            return false;
    }
}

struct Keys {
    bool space = false;
    bool ctrl = false;
};

inline float MapDelta(float dt, Window window, Keys keys, bool resting) {
    // the normal tick skips native's 10x wait speed
    if (window == Window::Map && keys.space && keys.ctrl && !resting) return dt * 10.f;
    return dt;
}

struct Clock {
    bool paused = false;
    bool held = false;

    bool Input(Keys keys, bool enabled) {
        const bool toggle = keys.space && !held && !keys.ctrl && enabled;
        // releasing ctrl first shouldn't turn the same space press into a pause
        held = keys.space;
        if (toggle) paused = !paused;
        return toggle;
    }

    bool NeedsTick(Window window, bool alreadyTicked) const {
        return !paused && !alreadyTicked && window != Window::Map;
    }
};

} // namespace realtime
