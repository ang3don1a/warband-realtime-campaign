#include "clock.h"
#include <warbfuncs.h>

#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace {

using namespace realtime;
using UpdateMapFn = void(__attribute__((thiscall))*)(wb::Game*, float);
using warbfuncs::Memory;

Clock clockState;
wb::Game* campaign = nullptr;
bool mapTicked = false;
bool visitedMap = false;
warbfuncs::TrampolineHook mapHook;

const std::vector<uint8_t> spaceWait{0x74, 0x5C};
const std::vector<uint8_t> skipWait{0xEB, 0x5C};
const std::vector<uint8_t> autoPause{0x8B, 0x86, 0x24, 0x42, 0x01, 0, 0x85, 0xC0};
std::vector<uint8_t> normalTick;

bool Active(wb::Game* game) {
    return game && wb::GetMetaMissionScene() &&
           wb::Field<int>(game, wb::addr::game_off::kStarted) && wb::GetPartiesNumCreated(game);
}

bool CanRun(Window window) {
    return RunsClock(window, visitedMap || window == Window::Map || wb::IsWindowOpen(Window::Map),
                     wb::IsWindowOpen(Window::Tactical));
}

void __attribute__((thiscall)) UpdateMap(wb::Game* game, float dt) {
    mapTicked = true;
    if (!game) return;
    if (game == campaign && CanRun(static_cast<Window>(wb::GetTopWindowType()))) {
        if (clockState.paused) {
            wb::Field<float>(game, wb::addr::game_off::kTimeMultiplier) = 0.f;
            return;
        }
        wb::Field<uint8_t>(game, wb::addr::game_off::kPaused) = 0;
    }
    mapHook.Original<UpdateMapFn>()(game, dt);
}

void OnFrame(wb::Game* game, int topWin, float dt) {
    const auto window = static_cast<Window>(topWin);
    const bool ticked = mapTicked;
    mapTicked = false;
    const bool down = wb::IsKeyDown(wb::kDikSpace);
    if (window == Window::Initial || window == Window::Loading ||
        window == Window::Starting || !Active(game)) {
        visitedMap = false;
        campaign = nullptr;
        clockState = {false, down};
        return;
    }
    if (campaign != game) {
        visitedMap = false;
        campaign = game;
        clockState = {false, down};
        LOG_INFO("RT", "campaign loaded");
    }

    // opening inventory may replace the map instead of stacking on top.
    if (window == Window::Map) visitedMap = true;
    if (window == Window::Tactical) visitedMap = false;

    // space is still jump in a scene, even with notes open on top.
    const bool running = CanRun(window);
    if (clockState.Input(down, running && !warbfuncs::ui::IsTypingInTextBox())) {
        wb::DisplayHudMessage(clockState.paused ? "[RT] Paused" : "[RT] Running",
                              clockState.paused ? 0xFFFFD060u : 0xFF80FF80u);
    }
    if (!running) return;

    // keep manual pause local. the game's pause flag also freezes scenes.
    if (clockState.paused) {
        wb::Field<float>(game, wb::addr::game_off::kTimeMultiplier) = 0.f;
        return;
    }
    if (clockState.NeedsTick(window, ticked) && std::isfinite(dt) && dt > 0.f) {
        auto& paused = wb::Field<uint8_t>(game, wb::addr::game_off::kPaused);
        const auto before = paused;
        paused = 0;
        mapHook.Original<UpdateMapFn>()(game, std::min(dt, 0.1f));
        if (wb::GetCurGame() == game && wb::GetTopWindowType() == topWin) paused = before;
    }
}

bool Install() {
    using namespace wb::addr;
    // update_map pushed zero onto the x87 stack before this branch. pop it once.
    normalTick = {0xDD, 0xD8, 0xE9, 0, 0, 0, 0, 0x90};
    const auto offset = kUpdateMapNormalTick - (kPatchUpdateMapAuto + 7);
    static_assert(sizeof(offset) == 4);
    std::memcpy(normalTick.data() + 3, &offset, 4);

    if (!Memory::PatchBytes(kPatchMapWinSpaceWait, spaceWait, skipWait)) return false;
    if (!Memory::PatchBytes(kPatchUpdateMapAuto, autoPause, normalTick)) {
        Memory::PatchBytes(kPatchMapWinSpaceWait, skipWait, spaceWait);
        return false;
    }
    if (!Memory::InstallDetour(kGameUpdateMap, reinterpret_cast<void*>(&UpdateMap), 8,
            {0xD9, 0xEE, 0x81, 0xEC, 0x9C, 0, 0, 0}, mapHook)) {
        Memory::PatchBytes(kPatchUpdateMapAuto, normalTick, autoPause);
        Memory::PatchBytes(kPatchMapWinSpaceWait, skipWait, spaceWait);
        return false;
    }
    warbfuncs::OnFrameTick(OnFrame);
    LOG_INFO("RT", "ready");
    return true;
}

void Uninstall() {
    if (!mapHook.active) return;
    Memory::RemoveDetour(mapHook);
    Memory::PatchBytes(wb::addr::kPatchUpdateMapAuto, normalTick, autoPause);
    Memory::PatchBytes(wb::addr::kPatchMapWinSpaceWait, skipWait, spaceWait);
}

} // namespace

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        warbfuncs::InitOptions opts;
        opts.logFileName = "realtime_campaign.log";
        opts.installMainMenuHook = false;
        if (!warbfuncs::Init(opts)) return FALSE;
        if (!Install()) {
            warbfuncs::Shutdown();
            return FALSE;
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        Uninstall();
        warbfuncs::Shutdown();
    }
    return TRUE;
}
