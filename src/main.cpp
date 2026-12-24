#include <Geode/Geode.hpp>

using namespace geode::prelude;

$execute {
    listenForKeybindSettingPresses("jump-key", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (repeat) return ListenerResult::Propagate;

        if (auto pl = PlayLayer::get()) {
            pl->handleButton(down, 1, true);
            return ListenerResult::Stop;
        }

        if (auto lel = LevelEditorLayer::get()) {
            if (lel->m_playbackMode == PlaybackMode::Playing) {
                lel->handleButton(down, 1, true);
                return ListenerResult::Stop;
            }
        }

        return ListenerResult::Propagate;
    });

    listenForKeybindSettingPresses("checkpoint-key", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (!down || repeat) return ListenerResult::Propagate;

        if (auto pl = PlayLayer::get()) {
            if (pl->m_isPracticeMode) {
                pl->markCheckpoint();
                return ListenerResult::Stop;
            }
        }

        return ListenerResult::Propagate;
    });

    listenForKeybindSettingPresses("restart-key", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (!down || repeat) return ListenerResult::Propagate;

        if (auto pl = PlayLayer::get()) {
            pl->resetLevel();
            return ListenerResult::Stop;
        }

        return ListenerResult::Propagate;
    });
}
