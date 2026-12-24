#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/EditorUI.hpp>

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

class $modify(iPadEditorJumpHook, EditorUI) {
    void keyDown(enumKeyCodes key, double timestamp) {
        if (m_editorLayer && m_editorLayer->m_playbackMode == PlaybackMode::Playing) {
            if (matchesSettingKey("jump-key", key, KEY_Space)) {
                m_editorLayer->handleButton(true, 1, true);
                return;
            }
        }
        EditorUI::keyDown(key, timestamp);
    }

    void keyUp(enumKeyCodes key, double timestamp) {
        if (m_editorLayer && m_editorLayer->m_playbackMode == PlaybackMode::Playing) {
            if (matchesSettingKey("jump-key", key, KEY_Space)) {
                m_editorLayer->handleButton(false, 1, true);
                return;
            }
        }
        EditorUI::keyUp(key, timestamp);
    }
};
