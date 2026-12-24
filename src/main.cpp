#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

static bool isKeyBound(std::string_view id, enumKeyCodes key, enumKeyCodes fallback) {
    if (auto setting = Mod::get()->getSetting(id)) {
        auto binds = Mod::get()->getSettingValue<std::vector<geode::Keybind>>(id);
        if (!binds.empty()) {
            for (auto const& b : binds) {
                if (b.key == key) return true;
            }
            return false;
        }
    }
    return key == fallback;
}

class $modify(iPadJumpKeyHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat) {
            if (isKeyBound("jump-key", key, KEY_Space)) {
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

            if (down && isKeyBound("checkpoint-key", key, KEY_Z)) {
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
