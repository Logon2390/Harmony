#include "KeybindManager.hpp"
#include <Geode/loader/ModEvent.hpp>

geode::ListenerHandle KeybindManager::bindKeybind(const char* settingKey, Action& action) {
    return KeybindSettingPressedEventV3(Mod::get(), settingKey).listen(
        [&action](Keybind const&, bool down, bool repeat, double) -> bool {
            if (!down || repeat || !action) return false;
            action();
            return true;
        });
}

void KeybindManager::init() {
    if (m_initialized) return;
    m_initialized = true;

    m_generateKeybind = bindKeybind("generate-palette-keybind", m_generate);
    m_nextKeybind = bindKeybind("next-palette-keybind", m_next);
    m_prevKeybind = bindKeybind("prev-palette-keybind", m_prev);
    m_saveKeybind = bindKeybind("save-palette-keybind", m_save);
    m_gradientKeybind = bindKeybind("toggle-gradient-keybind", m_gradient);
    m_overlayNextKeybind = bindKeybind("simulation-next-palette-keybind", m_overlayNext);
    m_overlayPrevKeybind = bindKeybind("simulation-prev-palette-keybind", m_overlayPrev);
    m_overlayShuffleKeybind = bindKeybind("simulation-shuffle-keybind", m_overlayShuffle);
}

void KeybindManager::setPopupActions(Action generate, Action next, Action prev, Action save, Action gradient) {
    init();
    m_generate = std::move(generate);
    m_next = std::move(next);
    m_prev = std::move(prev);
    m_save = std::move(save);
    m_gradient = std::move(gradient);
}

void KeybindManager::clearPopupActions() {
    m_generate = nullptr;
    m_next = nullptr;
    m_prev = nullptr;
    m_save = nullptr;
    m_gradient = nullptr;
}

void KeybindManager::setOverlayActions(Action next, Action prev, Action shuffle) {
    init();
    m_overlayNext = std::move(next);
    m_overlayPrev = std::move(prev);
    m_overlayShuffle = std::move(shuffle);
}

void KeybindManager::clearOverlayActions() {
    m_overlayNext = nullptr;
    m_overlayPrev = nullptr;
    m_overlayShuffle = nullptr;
}

$on_mod(Loaded) {
    KeybindManager::get().init();
}
