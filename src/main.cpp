#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

class $modify(iPadJumpKeyHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat) {
            if (key == KEY_Space) {
                if (auto bgl = GJBaseGameLayer::get()) {
                    if (auto lel = LevelEditorLayer::get()) {
                        if (lel->m_playbackMode != PlaybackMode::Playing) {
                            return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
                        }
                    }
                    bgl->handleButton(down, 1, true);
                    return true;
                }
            }

            if (down && key == KEY_Z) {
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
