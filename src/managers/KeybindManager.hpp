#pragma once
#include <Geode/loader/SettingV3.hpp>
#include <functional>

using namespace geode::prelude;

class KeybindManager {
public:
    using Action = std::function<void()>;

    static KeybindManager& get() {
        static KeybindManager instance;
        return instance;
    }

    void init();
    void setPopupActions(Action generate, Action next, Action prev, Action save, Action gradient);
    void clearPopupActions();
    void setOverlayActions(Action next, Action prev, Action shuffle);
    void clearOverlayActions();

private:
    KeybindManager() = default;
    geode::ListenerHandle bindKeybind(const char* settingKey, Action& action);

    bool m_initialized = false;
    Action m_generate;
    Action m_next;
    Action m_prev;
    Action m_save;
    Action m_gradient;
    Action m_overlayNext;
    Action m_overlayPrev;
    Action m_overlayShuffle;

    geode::ListenerHandle m_generateKeybind;
    geode::ListenerHandle m_nextKeybind;
    geode::ListenerHandle m_prevKeybind;
    geode::ListenerHandle m_saveKeybind;
    geode::ListenerHandle m_gradientKeybind;
    geode::ListenerHandle m_overlayNextKeybind;
    geode::ListenerHandle m_overlayPrevKeybind;
    geode::ListenerHandle m_overlayShuffleKeybind;
};
