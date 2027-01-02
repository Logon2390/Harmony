#pragma once
#include "../events/Events.hpp"
#include "../managers/SettingsManager.hpp"
#include "../managers/DataManager.hpp"
#include "../managers/SimulationManager.hpp"
#include "../network/HueMintService.hpp"
#include "../utils/ColorUtils.hpp"
#include "HsvWidgetHost.hpp"

using namespace geode::prelude;

class MainPopup : public Popup, public HsvWidgetHost {
public:
    static MainPopup* create();
    ~MainPopup();

protected:
    ColorUtils& utils = ColorUtils::get();
    DataManager& data = DataManager::get();
    SettingsManager& manager = SettingsManager::get();
    SimulationManager& simulation = SimulationManager::get();
    HueMintService& service = HueMintService::get();
    geode::ListenerHandle m_toggleHandle;
    geode::ListenerHandle m_colorSettingsHandle;
    geode::ListenerHandle m_paletteHandle;
    Ref<CCArray> m_colorButtons;
    TextInput* m_nameInput;
    LoadingSpinner* m_spinner = nullptr;
    CCLabelBMFont* m_infoLabel;
    CCLabelBMFont* m_simulationColorsLabel;
    CCLabelBMFont* m_simulationSavedLabel;
    CCLabelBMFont* m_simulationSkippedLabel;
    CircleButtonSprite* m_generateSpr;
    CCMenuItemSpriteExtra* m_generate;
    CCMenuItemSpriteExtra* m_save;
    CCMenuItemSpriteExtra* m_historyBtn;
    CCMenuItemSpriteExtra* m_test;
    CCMenuItemToggler* m_gradientToggler;
    CCLabelBMFont* m_gradientLabel;
    bool m_saveIsUpdate = false;
    CCMenuItemSpriteExtra* m_prev;
    CCMenuItemSpriteExtra* m_next;
    CCMenuItemSpriteExtra* m_hsvBtn;
    CCMenuItemSpriteExtra* m_hsvSplitBtn;
    CCMenuItemSpriteExtra* m_hideBtn;
    CCMenu* m_optsBar;
    CCMenu* m_colorsMenu;
    CCMenu* m_testMenu;
    NineSlice* m_testModeBG = nullptr;
    ccHSVValue m_hsvValue = ColorUtils::HSV_IDENTITY;
    int m_singleHsvIndex = -1;
    ccHSVValue m_singleHsvValue = ColorUtils::HSV_IDENTITY;
    std::array<int, 12> m_singleHsvBtnState; // -1 unknown, 0 off, 1 on
    bool m_showColorMenu = true;
    bool m_isLoaded = false;
    bool m_hsvMode = false;
    bool m_hsvSplit = false;
    int m_swapIndex = -1;
    const float width = 440.f;
    const float height = 260.f;
    const float cropWidth = width - 20.f;

    bool init() override;
    void loadLastState();

    void onHsvValueChanged(const ccHSVValue& value) override;
    bool supportsHsvApply() const override { return true; }
    void onHsvApplyRequested() override;
    void applyHsv();
    void updateHsvLayout();
    void resetHsvState(bool resetValues);

    void onReset(CCObject* sender);
    void onSave(CCObject* sender);
    void onHistory(CCObject* sender);
    void onHide(CCObject* sender);
    void onInfo(CCObject* sender);
    void onSettings(CCObject* sender);
    void onColorChannel(CCObject* sender);
    void onGeneratePalette(CCObject* sender);
    void onSavePalette(CCObject* sender);
    void onHsvToggle(CCObject* sender);
    void onHsvSplitToggle(CCObject* sender);
    void onGradientToggle(CCObject* sender);
    void toggleGradient();
    void onNextPalette(CCObject* sender);
    void onPrevPalette(CCObject* sender);
    void onLockColorChannel(CCObject* sender);
    void onSwapColorChannel(CCObject* sender);
    void onColorChannelHarmonies(CCObject* sender);
    void onColorChannelHsv(CCObject* sender);
    void onSimulationToggle(CCObject* sender);
    void onSimulationSettings(CCObject* sender);
    void onSimulationInfo(CCObject* sender);

    void updateColorSprites(std::vector<std::string> colors);
    void updateInfoLabel();
    void updateSimulationLabels();
    void updateColorButton(CCMenuItemSpriteExtra *btn, int index, int limit, bool hsv);
    void updateNavigationButtons();
    void updateLockButton(int index, bool locked);
    void updateSingleHsvButton(int index);
    void updateSaveButton();
    void updateHistoryButton();
    void updateNameInput();
    void updateTestButton();
    void syncGradientToggler();
    void updateUI();

    void applyLoadedPalette();
    void handleReset();
    void handleHide(bool show);

    bool hasModalOpen() const;
    int getCurrentColorLimit();
};
