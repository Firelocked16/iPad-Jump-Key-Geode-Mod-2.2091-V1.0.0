#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

static bool matchesSettingKey(std::string_view settingID, enumKeyCodes key, enumKeyCodes fallback) {
    auto binds = Mod::get()->getSettingValue<std::vector<geode::Keybind>>(settingID);
    if (binds.empty()) {
        return key == fallback;
    }
    for (auto const& bind : binds) {
        if (bind.key == key) {
            return true;
        }
    }
    return false;
}

class $modify(iPadJumpKeyHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat) {
            if (matchesSettingKey("jump-key", key, KEY_Space)) {
                if (auto pl = PlayLayer::get()) {
                    pl->handleButton(down, 1, true);
                    return true;
                }
                if (auto lel = LevelEditorLayer::get()) {
                    if (lel->m_playbackMode == PlaybackMode::Playing) {
                        lel->handleButton(down, 1, true);
                        return true;
                    }
                }
            }

            if (down && matchesSettingKey("checkpoint-key", key, KEY_Z)) {
                if (auto pl = PlayLayer::get()) {
                    if (pl->m_isPracticeMode) {
                        pl->markCheckpoint();
                        return true;
                    }
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
    }
};
