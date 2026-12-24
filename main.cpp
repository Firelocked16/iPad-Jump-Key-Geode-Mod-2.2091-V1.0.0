#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

namespace {
    bool g_isHoldingJump = false;

    void setJumpPressed(bool down) {
        if (g_isHoldingJump == down) return;
        g_isHoldingJump = down;

        if (auto* pl = PlayLayer::get()) {
            pl->queueButton(static_cast<int>(PlayerButton::Jump), down, false, 0.0);
        }
    }
}

$on_mod(Loaded) {
    // Geode v6 native keybind listener (automatically works with the "jump-key" setting in mod.json)
    listenForKeybindSettingPresses("jump-key", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (repeat) return;
        setJumpPressed(down);
    });
}

// Fallback CCKeyboardDispatcher hook in case iOS Bluetooth HID events bypass Geode's keybind dispatcher
class $modify(KeyboardJumpDispatcherHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat && PlayLayer::get()) {
            auto binds = Mod::get()->getSettingValue<std::vector<Keybind>>("jump-key");
            bool matchesJumpKey = false;

            if (binds.empty()) {
                matchesJumpKey = (key == KEY_Space);
            } else {
                for (auto const& bind : binds) {
                    if (bind.key == key) {
                        matchesJumpKey = true;
                        break;
                    }
                }
            }

            if (matchesJumpKey) {
                setJumpPressed(down);
                return true;
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
    }
};

// Reset held state cleanly when leaving or restarting a level
class $modify(KeyboardJumpPlayLayerHook, PlayLayer) {
    void onQuit() {
        g_isHoldingJump = false;
        PlayLayer::onQuit();
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (g_isHoldingJump) {
            this->queueButton(static_cast<int>(PlayerButton::Jump), true, false, 0.0);
        }
    }
};
