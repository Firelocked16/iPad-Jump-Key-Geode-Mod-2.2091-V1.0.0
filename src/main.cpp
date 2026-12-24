#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

static bool matchesSettingKey(std::string_view settingID, enumKeyCodes key) {
    auto binds = Mod::get()->getSettingValue<std::vector<geode::Keybind>>(settingID);
    for (auto const& bind : binds) {
        if (bind.key == key && bind.modifiers == KeyboardModifier::None) {
            return true;
        }
    }
    return false;
}

class $modify(iPadJumpKeyHook, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (!repeat) {
            if (matchesSettingKey("jump-key", key)) {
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

            if (down && matchesSettingKey("checkpoint-key", key)) {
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
