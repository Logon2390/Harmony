#pragma once
#include "../managers/SettingsManager.hpp"
#include <unordered_map>

using namespace geode::prelude;

class HistoryPopup : public geode::Popup {
public:
    std::function<void()> onLoadPalette = []() {};
    std::function<void()> onHistoryCleared = []() {};
    static HistoryPopup* create();

protected:
    DataManager& m_manager = DataManager::get();
    SettingsManager& m_settings = SettingsManager::get();
    std::vector<PaletteHistoryEntry> m_items;
    std::unordered_map<int, CCNode*> m_rows;
    ScrollLayer* m_layer = nullptr;
    Scrollbar* m_scrollbar = nullptr;
    CCLabelBMFont* m_emptyLabel = nullptr;
    CCMenuItemSpriteExtra* m_clearBtn = nullptr;
    float m_contentHeight = 0.f;

    static constexpr float width = 400.f;
    static constexpr float contentWidth = width - 20.f;
    static constexpr float viewHeight = 170.f;
    static constexpr float viewOffsetY = 8.f;
    static constexpr float rowHeight = 36.f;
    static constexpr float rowStep = rowHeight + 3.f;
    static constexpr float cornerMargin = 12.f;

    bool init();
    void buildList();
    void updateVisibleRows(float dt);

    static const char* rowButtonBg(bool enabled);
    CCMenuItemSpriteExtra* createRowButton(const char* text, const char* iconSpr, bool enabled, cocos2d::SEL_MenuHandler selector);
    void setRowButtonState(CCMenuItemSpriteExtra* btn, const char* text, bool enabled);
    const PaletteHistoryEntry* entryFromButton(CCMenuItemSpriteExtra* btn) const;
    CCNode* createRow(const PaletteHistoryEntry& entry, int index);
    void onColorSelect(CCObject* sender);
    void onSave(CCObject* sender);
    void onLoad(CCObject* sender);
    void onClear(CCObject* sender);
};
