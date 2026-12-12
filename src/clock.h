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

struct Clock {
    bool paused = false;
    bool held = false;

    bool Input(bool down, bool enabled) {
        const bool toggle = down && !held && enabled;
        held = down;
        if (toggle) paused = !paused;
        return toggle;
    }

    bool NeedsTick(Window window, bool alreadyTicked) const {
        return !paused && !alreadyTicked && window != Window::Map;
    }
};

} // namespace realtime
