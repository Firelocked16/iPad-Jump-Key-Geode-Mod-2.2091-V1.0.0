#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

class $modify(iPadJumpKeyHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat) {
            auto jumpKey = Mod::get()->getSettingValue<geode::Keybind>("jump-key");
            if (key == jumpKey.key) {
                if (auto pl = PlayLayer::get()) {
                    pl->handleButton(down, 1, true);
                    return true;
                }
                if (auto lel = LevelEditorLayer::get()) {
                    if (lel->m_playbackMode != PlaybackMode::Not) {
                        lel->handleButton(down, 1, true);
                        return true;
                    }
                }
            }

            if (down) {
                auto cpKey = Mod::get()->getSettingValue<geode::Keybind>("checkpoint-key");
                if (key == cpKey.key) {
                    if (auto pl = PlayLayer::get()) {
                        if (pl->m_isPracticeMode) {
                            pl->markCheckpoint();
                            return true;
                        }
                    }
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
    }
};
