#include "MainPopup.hpp"
#include "../builders/SpriteBuilder.hpp"
#include "../ui/HistoryPopup.hpp"
#include "../ui/HarmonyPopup.hpp"
#include "../ui/SavedPopup.hpp"
#include "../ui/SettingsPopup.hpp"
#include "../ui/SimulationPopup.hpp"
#include "../managers/KeybindManager.hpp"
#include <Geode/ui/Layout.hpp>
#include <Geode/ui/SpacerNode.hpp>

MainPopup *MainPopup::create() {
  auto popup = new MainPopup();
  if (popup->init()) {
    popup->autorelease();
    return popup;
  }
  delete popup;
  return nullptr;
}

MainPopup::~MainPopup() {
  KeybindManager::get().clearPopupActions();
}

bool MainPopup::init() {
  if (!Popup::init(width, height))
    return false;

  m_isLoaded = service.getPoolSize() > 0;
  m_colorButtons = CCArray::createWithCapacity(manager.MAX_COLORS);
  m_singleHsvBtnState.fill(-1);

  auto resetSpr = CircleButtonSprite::create(
      // @geode-ignore(unknown-resource)
      CCSprite::createWithSpriteFrameName("geode.loader/reload-gold.png"),
      CircleBaseColor::Green, CircleBaseSize::Tiny);

  auto folderSpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName(SpriteBuilder::folderBtnSprName),
      CircleBaseColor::Green, CircleBaseSize::Tiny);

  auto hideSpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName(SpriteBuilder::hideSprName),
      CircleBaseColor::Green, CircleBaseSize::Tiny);

  auto hsvLabel = CCLabelBMFont::create("HSV", SpriteBuilder::bigFontName);
  hsvLabel->setScale(0.6f);
  auto hsvBtnSpr = CircleButtonSprite::create(hsvLabel, CircleBaseColor::Green, CircleBaseSize::Tiny);

  auto splitSpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName(SpriteBuilder::extendedIconSprName),
      CircleBaseColor::Green, CircleBaseSize::Tiny);
  splitSpr->setTopRelativeScale(0.6f);

  auto settingsSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::optionsBtnSprName);
  settingsSpr->setScale(0.55f);

  auto saveSpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName(SpriteBuilder::saveIconSprName),
      CircleBaseColor::Green, CircleBaseSize::Tiny);
  saveSpr->setTopRelativeScale(0.8f);
  m_save = CCMenuItemSpriteExtra::create(saveSpr, this, menu_selector(MainPopup::onSavePalette));
  m_save->setVisible(m_isLoaded);
  m_save->setEnabled(m_isLoaded);

  auto historySpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName(SpriteBuilder::recentIconSprName),
      CircleBaseColor::Green, CircleBaseSize::Tiny);
  m_historyBtn = CCMenuItemSpriteExtra::create(historySpr, this, menu_selector(MainPopup::onHistory));

  m_hsvBtn = CCMenuItemSpriteExtra::create(hsvBtnSpr, this, menu_selector(MainPopup::onHsvToggle));
  m_hsvSplitBtn = CCMenuItemSpriteExtra::create(splitSpr, this, menu_selector(MainPopup::onHsvSplitToggle));
  m_hsvSplitBtn->setVisible(false);
  m_hideBtn = CCMenuItemSpriteExtra::create(hideSpr, this, menu_selector(MainPopup::onHide));

  CCMenu *optionsMenu = CCMenu::create(
      CCMenuItemSpriteExtra::create(settingsSpr, this, menu_selector(MainPopup::onSettings)),
      CCMenuItemSpriteExtra::create(folderSpr, this, menu_selector(MainPopup::onSave)),
      CCMenuItemSpriteExtra::create(resetSpr, this, menu_selector(MainPopup::onReset)),
      m_hideBtn,
      m_hsvBtn,
      m_hsvSplitBtn,
      m_historyBtn,
      m_save,
      nullptr);

  RowLayout *mainLayout = RowLayout::create();
  mainLayout->setGap(0.f)
      ->setAxisAlignment(AxisAlignment::Center)
      ->setCrossAxisLineAlignment(AxisAlignment::Center)
      ->setCrossAxisOverflow(false)
      ->setAutoScale(false);

  ColumnLayout *optionsLayout = ColumnLayout::create();
  optionsLayout->setGap(2.f)
      ->setAxisAlignment(AxisAlignment::Even)
      ->setCrossAxisLineAlignment(AxisAlignment::Center)
      ->setCrossAxisOverflow(false)
      ->setAutoScale(true);

  m_mainLayer->addChildAtPosition(optionsMenu, Anchor::TopRight,
                                  ccp(-10.f, -20.f));
  optionsMenu->setAnchorPoint(ccp(1.f, 0.5f));
  optionsMenu->setContentSize({280.f, 50.f});
  optionsMenu->setLayout(RowLayout::create()
                             ->setGap(0.5f)
                             ->setAxisAlignment(AxisAlignment::End)
                             ->setCrossAxisLineAlignment(AxisAlignment::Center)
                             ->setAxisReverse(true)
                             ->setCrossAxisOverflow(false)
                             ->setAutoScale(false));

  NineSlice *optsBG = NineSlice::create(SpriteBuilder::backgroundSprName, {0.0f, 0.0f, 80.0f, 80.0f});
  m_mainLayer->addChildAtPosition(optsBG, Anchor::Center, ccp(0.f, -10.f));
  optsBG->setContentSize({420.f, 50.f});
  optsBG->setColor(ccBLACK);
  optsBG->setOpacity(75);
  optsBG->setZOrder(1);

  m_optsBar = CCMenu::create();
  m_optsBar->setContentSize({400.f, 40.f});
  m_optsBar->setLayout(RowLayout::create()
                           ->setGap(10.f)
                           ->setAxisAlignment(AxisAlignment::Start)
                           ->setCrossAxisAlignment(AxisAlignment::Center)
                           ->setCrossAxisLineAlignment(AxisAlignment::Center)
                           ->setCrossAxisOverflow(false)
                           ->setAutoScale(false));
  optsBG->addChildAtPosition(m_optsBar, Anchor::Center, ccp(0.f, -12.5f));

  m_gradientToggler = CCMenuItemToggler::createWithSize(
      SpriteBuilder::checkOffSprName, SpriteBuilder::checkOnSprName, this,
      menu_selector(MainPopup::onGradientToggle), 0.4f);
  m_gradientToggler->toggle(manager.isGradientActive());
  m_gradientToggler->setLayoutOptions(AxisLayoutOptions::create()->setNextGap(2.f));

  m_gradientLabel = CCLabelBMFont::create("Gradient mode", SpriteBuilder::bigFontName);
  m_gradientLabel->setScale(0.35f);
  m_gradientLabel->setAnchorPoint(ccp(0.f, 0.5f));

  m_testModeBG = NineSlice::create(SpriteBuilder::backgroundSprName, {0.0f, 0.0f, 80.0f, 80.0f}, {20.f, 20.f, 20.f, 20.f});
  m_testModeBG->setAnchorPoint({1.f, 0.f});
  m_testModeBG->setContentSize({ cropWidth, 80.f});
  m_mainLayer->addChildAtPosition(m_testModeBG, Anchor::BottomRight, ccp(-10.f, 10.f));
  m_testModeBG->setColor(ccBLACK);
  m_testModeBG->setOpacity(75);
  m_testModeBG->setZOrder(1);
  // anchor layout so the panel's children re-position when it is resized
  m_testModeBG->setLayout(AnchorLayout::create());

  m_colorsMenu = CCMenu::create();
  m_colorsMenu->setZOrder(2);
  m_colorsMenu->setAnchorPoint(ccp(0.5f, 1.f));
  m_colorsMenu->setContentSize(ccp(cropWidth, 100.f));
  m_mainLayer->addChildAtPosition(m_colorsMenu, Anchor::Top, ccp(0.f, -40.f));
  m_colorsMenu->setLayout(mainLayout);

  for (size_t i = 0; i < SettingsManager::MAX_COLORS; i++) {
    CCLabelBMFont *label = CCLabelBMFont::create((std::to_string(i + 1)).c_str(), SpriteBuilder::bigFontName);
    label->setZOrder(3);
    label->setScale(0.3f);

    CCSprite *lockSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::lockOpenSprName);
    CCMenuItemSpriteExtra *lockBtn = CCMenuItemSpriteExtra::create(lockSpr, this, menu_selector(MainPopup::onLockColorChannel));
    lockBtn->setID("lock");
    lockBtn->m_scaleMultiplier = 1.1f;

    CCSprite *infoSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::infoIconName);
    CCMenuItemSpriteExtra *infoBtn = CCMenuItemSpriteExtra::create(infoSpr, this, menu_selector(MainPopup::onColorChannelHarmonies));
    infoBtn->setID("info");
    infoBtn->m_scaleMultiplier = 1.1f;

    CCSprite *swapSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::swapBtnSprName);
    swapSpr->setRotation(90.f);
    swapSpr->setColor(ccc3(0, 225, 255));

    CCMenuItemSpriteExtra *swapBtn = CCMenuItemSpriteExtra::create(swapSpr, this, menu_selector(MainPopup::onSwapColorChannel));
    swapBtn->setID("swap");
    swapBtn->m_scaleMultiplier = 1.1f;

    CCSprite *hsvIconSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::extendedIconSprName);
    hsvIconSpr->setScale(0.9f);

    CCMenuItemSpriteExtra *hsvColorBtn = CCMenuItemSpriteExtra::create(hsvIconSpr, this, menu_selector(MainPopup::onColorChannelHsv));
    hsvColorBtn->setID("hsv");
    hsvColorBtn->m_scaleMultiplier = 1.1f;

    CCMenu *colorMenu = CCMenu::create();
    colorMenu->setID("menu");
    colorMenu->setTag(i);
    colorMenu->setScale(0.6f);
    colorMenu->setZOrder(3);
    colorMenu->setContentSize(ccp(20.f, 70.f));
    colorMenu->setLayout(optionsLayout);
    colorMenu->addChild(lockBtn);
    colorMenu->addChild(infoBtn);
    colorMenu->addChild(swapBtn);
    colorMenu->addChild(hsvColorBtn);
    colorMenu->updateLayout();

    // init button with a default values, this will be updated in updateUI and loadLastState
    CCMenuItemSpriteExtra *item = CCMenuItemSpriteExtra::create(CCSprite::create(), this, menu_selector(MainPopup::onColorChannel));
    m_colorButtons->addObject(item);

    item->m_scaleMultiplier = 1.f;
    item->setNormalImage(SpriteBuilder::createColorSpr(item, i, manager.getRequest().num_colors));
    item->setVisible(false);
    item->addChildAtPosition(label, Anchor::TopRight, ccp(-10.f, -10.f));
    item->addChildAtPosition(colorMenu, Anchor::Center);
    m_colorsMenu->addChild(item);
  }

  m_nameInput = TextInput::create(150.f, "Palette name", SpriteBuilder::goldFontName);
  m_nameInput->setString("Palette name");
  m_nameInput->setCommonFilter(CommonFilter::Name);
  m_nameInput->setMaxCharCount(25);
  m_nameInput->setAlignment(geode::Label::Alignment::Left);
  m_nameInput->setAnchorPoint({0.f, 0.5f});
  m_nameInput->setScale(0.7f);
  m_nameInput->hideBG();
  m_mainLayer->addChildAtPosition(m_nameInput, Anchor::TopLeft, ccp(10.f, -30.f));

  m_generateSpr = CircleButtonSprite::create(
      CCSprite::createWithSpriteFrameName("icon.png"_spr),
      CircleBaseColor::Cyan, CircleBaseSize::Tiny);
  m_generate = CCMenuItemSpriteExtra::create(m_generateSpr, this, menu_selector(MainPopup::onGeneratePalette));
  m_generate->setScale(0.8f);
  m_generate->m_baseScale = 0.8f;

  CCSprite *prevSprite = SpriteBuilder::createArrow(ArrowSprite::Cyan);
  CCSprite *nextSprite = SpriteBuilder::createArrow(ArrowSprite::Cyan, true);
  m_prev = CCMenuItemSpriteExtra::create(prevSprite, this, menu_selector(MainPopup::onPrevPalette));
  m_next = CCMenuItemSpriteExtra::create(nextSprite, this, menu_selector(MainPopup::onNextPalette));
  m_prev->setScale(0.8f);
  m_prev->m_baseScale = 0.8f;
  m_next->setScale(0.8f);
  m_next->m_baseScale = 0.8f;
  m_prev->setVisible(false);
  m_next->setVisible(false);

  m_infoLabel = CCLabelBMFont::create("", SpriteBuilder::bigFontName);
  m_infoLabel->setScale(0.35f);
  m_infoLabel->setAnchorPoint(ccp(0.f, 0.5f));
  m_infoLabel->setVisible(m_isLoaded);

  m_optsBar->addChild(m_infoLabel);
  m_optsBar->addChild(m_gradientToggler);
  m_optsBar->addChild(m_gradientLabel);
  m_optsBar->addChild(SpacerNode::create());
  m_optsBar->addChild(m_prev);
  m_optsBar->addChild(m_next);
  m_optsBar->addChild(m_generate);

  CCLabelBMFont *simulationLabel = CCLabelBMFont::create("Palette Simulation Mode", SpriteBuilder::goldFontName);
  simulationLabel->setScale(0.4f);
  simulationLabel->setAnchorPoint(ccp(0.f, 0.5f));
  m_testModeBG->addChildAtPosition(simulationLabel, Anchor::TopLeft, ccp(10.f, -10.f));

  m_simulationColorsLabel = CCLabelBMFont::create("Modified Colors: 0", SpriteBuilder::bigFontName);
  m_simulationColorsLabel->setScale(0.3f);
  m_simulationColorsLabel->setAnchorPoint(ccp(0.f, 0.5f));
  m_testModeBG->addChildAtPosition(m_simulationColorsLabel, Anchor::TopLeft, ccp(10.f, -28.f));

  m_simulationSavedLabel = CCLabelBMFont::create("Saved Colors: 0", SpriteBuilder::bigFontName);
  m_simulationSavedLabel->setScale(0.3f);
  m_simulationSavedLabel->setAnchorPoint(ccp(0.f, 0.5f));
  m_testModeBG->addChildAtPosition(m_simulationSavedLabel, Anchor::TopLeft, ccp(10.f, -44.f));

  m_simulationSkippedLabel = CCLabelBMFont::create("Skipped Colors: 0", SpriteBuilder::bigFontName);
  m_simulationSkippedLabel->setScale(0.3f);
  m_simulationSkippedLabel->setAnchorPoint(ccp(0.f, 0.5f));
  m_testModeBG->addChildAtPosition(m_simulationSkippedLabel, Anchor::TopLeft, ccp(10.f, -60.f));

  m_testMenu = CCMenu::create();
  m_testMenu->setZOrder(2);
  m_testMenu->setContentSize(ccp(90.f, 30.f));
  m_testMenu->setAnchorPoint(ccp(1.f, 0.5f));
  m_testMenu->setLayout(RowLayout::create()
                            ->setGap(5.f)
                            ->setAxisAlignment(AxisAlignment::Even)
                            ->setCrossAxisOverflow(true)
                            ->setAutoScale(false));
  m_testModeBG->addChildAtPosition(m_testMenu, Anchor::BottomRight, ccp(-12.f, 26.f));

  const char *frame = simulation.isActive() ? SpriteBuilder::stopEditorBtnSprName : SpriteBuilder::playEditorBtnSprName;
  CCSprite *testSpr = CCSprite::createWithSpriteFrameName(frame);
  CCSprite *setupSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::optionsBtnSprName);
  CCSprite *helpSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::helpBtnSprName);

  testSpr->setScale(0.7f);
  setupSpr->setScale(0.55f);
  helpSpr->setScale(0.7f);

  m_test = CCMenuItemSpriteExtra::create(testSpr, testSpr, this, menu_selector(MainPopup::onSimulationToggle));
  CCMenuItemSpriteExtra *settingsBtn = CCMenuItemSpriteExtra::create(setupSpr, setupSpr, this, menu_selector(MainPopup::onSimulationSettings));
  CCMenuItemSpriteExtra *helpBtn = CCMenuItemSpriteExtra::create(helpSpr, helpSpr, this, menu_selector(MainPopup::onSimulationInfo));

  m_testMenu->addChild(helpBtn);
  m_testMenu->addChild(settingsBtn);
  m_testMenu->addChild(m_test);

  createHsvWidget(m_mainLayer, Anchor::BottomLeft, ccp(77.f, 50.f));
  m_hsvWidget->setScale(0.5f);

  updateHsvLayout();

  if (m_isLoaded) {
    loadLastState();
  } else {
    // updates color channels and buttons based on the current settings
    updateColorSprites(manager.getCurrentPalette().colors);
  }

  updateHistoryButton();
  optionsMenu->updateLayout();
  m_optsBar->updateLayout();
  m_colorsMenu->updateLayout();
  m_testMenu->updateLayout();

  m_toggleHandle = SimulationToggledEvent().listen([this]() {
    updateTestButton();
    updateSimulationLabels();
  });
  m_colorSettingsHandle = SimulationColorSettingsChangedEvent().listen([this]() {
    updateSimulationLabels();
  });
  m_paletteHandle = PaletteChangedEvent().listen([this]() {
    m_isLoaded = service.getPoolSize() > 0;
    updateColorSprites(manager.getCurrentPalette().colors);
    updateUI();
  });

  KeybindManager::get().setPopupActions(
      [this]() {
        if (!hasModalOpen()) onGeneratePalette(nullptr);
      },
      [this]() {
        if (!hasModalOpen() && m_isLoaded && service.getPoolSize() > 1) onNextPalette(nullptr);
      },
      [this]() {
        if (!hasModalOpen() && m_isLoaded && service.getPoolSize() > 1) onPrevPalette(nullptr);
      },
      [this]() {
        if (!hasModalOpen() && m_isLoaded && service.getPoolSize() > 0) onSavePalette(nullptr);
      },
      [this]() {
        if (!hasModalOpen()) toggleGradient();
      });
  return true;
}

void MainPopup::loadLastState() {
  updateColorSprites(manager.getCurrentPalette().colors);
  updateUI();
}

void MainPopup::onReset(CCObject *) {
  geode::createQuickPopup(
    "Reset all colors",
    "Are you sure you want to reset all colors? This will "
    "<cg>release all locked colors</c> and <cy>clear all color links</c>. "
    "If palette simulation is active, it will be stopped and every original "
    "color restored, including skipped channels.",
    "Cancel", "Reset", [this](auto, bool btn2) {
      if (btn2) {
        handleReset();
      }
    });
}

void MainPopup::applyLoadedPalette() {
  m_isLoaded = service.getPoolSize() > 0;
  updateUI();
  if (service.getPalettePool().currentItem == service.getPoolSize() - 1 || service.getPoolSize() == 0) {
    updateColorSprites(manager.getCurrentPalette().colors);
  }
}

void MainPopup::onSave(CCObject *) {
  SavedPopup *popup = SavedPopup::create();
  popup->onLoadPalette = [this]() { applyLoadedPalette(); };
  popup->show();
}

void MainPopup::onHistory(CCObject *) {
  HistoryPopup *popup = HistoryPopup::create();
  popup->onLoadPalette = [this]() { applyLoadedPalette(); };
  popup->onHistoryCleared = [this]() { updateHistoryButton(); };
  popup->show();
}

void MainPopup::onHide(CCObject *) { 
  m_showColorMenu = !m_showColorMenu;
  handleHide(m_showColorMenu);
  SpriteBuilder::setCircleButtonColor(m_hideBtn, !m_showColorMenu);
}

void MainPopup::onSettings(CCObject *) {
  auto settingsPopup = SettingsPopup::create();
  settingsPopup->show();
  settingsPopup->onColorsChanged = [this]() {
    syncGradientToggler();
    updateColorSprites(manager.getCurrentPalette().colors);
  };
}

void MainPopup::onColorChannel(CCObject *sender) {
  auto item = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto colorSpr = static_cast<CCSprite *>(item->getNormalImage());

  if (manager.isColorLocked(cc3bToHexString(colorSpr->getColor()))) {
    FLAlertLayer::create("This color is locked", "<cb>Unlock</c> this color to edit it.", "OK")->show();
    return;
  }

  auto color = static_cast<ccColor3B>(colorSpr->getColor());
  auto popup = ColorSelectPopup::create({0, 0, 0});
  popup->m_colorPicker->setColorTarget(colorSpr);
  popup->m_colorPicker->setColorValue(color);
  popup->show();
  return;
}

void MainPopup::onGeneratePalette(CCObject *) {
  if (service.isRequesting()) return;
  m_spinner = LoadingSpinner::create(15.f);
  m_generateSpr->getTopNode()->setVisible(false);
  m_generate->addChildAtPosition(m_spinner, Anchor::Center);
  m_generate->setEnabled(false);

  service.request([weak = geode::WeakRef(this)](Palette result, HueMintService::RequestStatus status) {
    if (auto self = weak.lock()) {
      self->m_spinner->removeFromParent();
      self->m_spinner = nullptr;
      self->m_generateSpr->getTopNode()->setVisible(true);
      self->m_generate->setEnabled(true);

      if (status == HueMintService::RequestStatus::Ok && !result.colors.empty()) {
        self->m_isLoaded = true;
        self->manager.clearLoaded();
        self->updateColorSprites(result.colors);
        self->updateUI();
        return;
      }

      std::string message;
      if (status == HueMintService::RequestStatus::RateLimited) {
        message = fmt::format("Rate limit exceeded. Please wait {} seconds before making another request.", self->service.getSecondsUntilNextSlot());
      }

      if (status == HueMintService::RequestStatus::Failed) {
        message = "Failed to generate palette. Please check your internet connection and try again.";
      }

      FLAlertLayer::create("Error", message, "OK")->show();
    }
  });
}

void MainPopup::onSavePalette(CCObject *sender) {
  SavedPalette &palette = manager.getCurrentPalette();
  // only a palette that exists in the saved list is an update
  if (data.exists(palette.id)) {
    std::string newName = m_nameInput->getString();
    geode::createQuickPopup(
        "Update palette", "Do you want to update this palette?", 
        "Cancel", "Update", [this, newName](auto, bool btn2) {
          if (btn2) {
            manager.setPaletteName(newName);
            data.update(manager.getCurrentPalette());
            Notification::create("Palette updated", NotificationIcon::Success)->show();
          }
        }
      );
      return;
  }

  data.create(manager.getCurrentPalette(), m_nameInput->getString());
  updateSaveButton();

  Notification::create("Palette saved", NotificationIcon::Success)->show();
}

void MainPopup::onHsvToggle(CCObject *) {
  m_hsvMode = !m_hsvMode;
  m_singleHsvIndex = -1;

  updateHsvLayout();
  SpriteBuilder::setCircleButtonColor(m_hsvBtn, m_hsvMode);
  SpriteBuilder::setCircleButtonColor(m_hsvSplitBtn, m_hsvMode && m_hsvSplit, 0.6f);
  updateColorSprites(manager.getCurrentPalette().colors);
}

void MainPopup::onHsvSplitToggle(CCObject *) {
  m_hsvSplit = !m_hsvSplit;
  SpriteBuilder::setCircleButtonColor(m_hsvSplitBtn, m_hsvMode && m_hsvSplit, 0.6f);
  updateColorSprites(manager.getCurrentPalette().colors);
}

// toggles HSV mode scoped to a single palette slot only
void MainPopup::onColorChannelHsv(CCObject *sender) {
  auto item = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto menu = static_cast<CCMenu *>(item->getParent());
  int index = menu->getTag();

  if (m_hsvMode && m_singleHsvIndex == index) {
    resetHsvState(false);
  } else {
    m_hsvMode = true;
    m_hsvSplit = true;
    m_singleHsvIndex = index;

    // sync from the widget so the slot reflects the widget's current value
    if (m_hsvWidget) m_singleHsvValue = m_hsvWidget->m_hsv;
  }

  updateHsvLayout();
  SpriteBuilder::setCircleButtonColor(m_hsvBtn, m_hsvMode);
  SpriteBuilder::setCircleButtonColor(m_hsvSplitBtn, m_hsvMode && m_hsvSplit, 0.6f);
  updateColorSprites(manager.getCurrentPalette().colors);
}

void MainPopup::onHsvValueChanged(const ccHSVValue &value) {
  if (m_singleHsvIndex >= 0) {
    m_singleHsvValue = value;
  } else {
    m_hsvValue = value;
  }
  applyHsv();
}

void MainPopup::applyHsv() {
  updateColorSprites(manager.getCurrentPalette().colors);
}

void MainPopup::updateHsvLayout() {
  if (m_hsvWidget) m_hsvWidget->setVisible(m_hsvMode);
  if (m_hsvSplitBtn) m_hsvSplitBtn->setVisible(m_hsvMode);

  if (m_testModeBG) {
    m_testModeBG->setContentSize({ m_hsvMode ? 275.f : cropWidth, 80.f });
    m_testModeBG->updateLayout();
  }

  // the split button changes visibility, so the options menu must re-layout
  if (m_hsvBtn && m_hsvBtn->getParent()) {
    static_cast<CCMenu *>(m_hsvBtn->getParent())->updateLayout();
  }
}

void MainPopup::resetHsvState(bool resetValues) {
  m_hsvMode = false;
  m_hsvSplit = false;
  m_singleHsvIndex = -1;

  if (resetValues) {
    m_hsvValue = ColorUtils::HSV_IDENTITY;
    m_singleHsvValue = ColorUtils::HSV_IDENTITY;
    resetHsvWidget();
  }
}

void MainPopup::onHsvApplyRequested() {
  bool single = m_singleHsvIndex >= 0;
  geode::createQuickPopup(
      "Apply HSV",
      single
          ? "This will <cr>replace</c> the selected color with the result of "
            "the HSV adjustment. This cannot be undone."
          : "This will <cr>replace</c> the current palette colors with the "
            "result of the HSV adjustment. This cannot be undone.",
      "Cancel", "Apply", [this, single](auto, bool btn2) {
        if (!btn2)
          return;

        if (single) {
          manager.applyHsv(m_singleHsvValue, m_singleHsvIndex);
        } else {
          manager.applyHsv(m_hsvValue);
        }

        resetHsvState(true);
        updateHsvLayout();
        SpriteBuilder::setCircleButtonColor(m_hsvBtn, m_hsvMode);
        SpriteBuilder::setCircleButtonColor(m_hsvSplitBtn, false, 0.6f);
        updateColorSprites(manager.getCurrentPalette().colors);

        Notification::create(
          "Palette colors replaced",
          NotificationIcon::Success)
          ->show();
      });
}

void MainPopup::onNextPalette(CCObject *sender) {
  updateColorSprites(manager.getNextPalette().colors);
  updateUI();

  if (simulation.isActive()) {
    simulation.replace();
  }
}

void MainPopup::onPrevPalette(CCObject *sender) {
  updateColorSprites(manager.getPrevPalette().colors);
  updateUI();

  if (simulation.isActive()) {
    simulation.replace();
  }
}

void MainPopup::onLockColorChannel(CCObject *sender) {
  auto item = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto menu = static_cast<CCMenu *>(item->getParent());
  int index = menu->getTag();

  if (index >= manager.getRequest().num_colors) {
    FLAlertLayer::create(
      "Color limit exceeded", 
      fmt::format("This color does not meet the current limit ({}). <cg> Increase </c> the color limit to <cp>lock this color.</c>", manager.getRequest().num_colors), "OK")->show();
    return;
  }

  NineSlice *colorSpr = static_cast<NineSlice *>(m_colorButtons->asExt<CCMenuItemSpriteExtra *>()[index]->getNormalImage());
  manager.toggleColorLock(index, cc3bToHexString(colorSpr->getColor()));
  updateLockButton(index, manager.isColorLocked(index));
}

void MainPopup::onSwapColorChannel(CCObject *sender) {
  auto item = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto menu = static_cast<CCMenu *>(item->getParent());
  int index = menu->getTag();

  if (manager.isColorLocked(index)) {
    FLAlertLayer::create("This color is locked", "<cb>Unlock</c> this color to swap it.", "OK")->show();
    return;
  }

  if (m_swapIndex == -1) {
    m_swapIndex = index;
    Notification::create("Select a color to swap with", NotificationIcon::Info)->show();
    return;
  }

  manager.swapColors(m_swapIndex, index);
  updateColorSprites(manager.getCurrentPalette().colors);
  if (simulation.isActive()) simulation.replace();
  m_swapIndex = -1;
}

void MainPopup::onColorChannelHarmonies(CCObject *sender) {
  auto item = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto menu = static_cast<CCMenu *>(item->getParent());
  int index = menu->getTag();

  auto colorSpr = static_cast<NineSlice *>(m_colorButtons->asExt<CCMenuItemSpriteExtra *>()[index]->getNormalImage());
  HarmonyPopup::create(colorSpr->getColor())->show();
}

void MainPopup::onSimulationToggle(CCObject *) {
  bool isActive = simulation.toggleSimulation();

  std::string message = isActive ? "Simulation mode activated" : "Simulation mode stopped, original colors restored";
  Notification::create(message.c_str(), NotificationIcon::Info)->show();
  updateTestButton();
  updateSimulationLabels();
}

void MainPopup::onSimulationSettings(CCObject *) { 
  auto popup = SimulationPopup::create();
  popup->show(); 
}

void MainPopup::onSimulationInfo(CCObject *) {
  geode::MDPopup::create(
      "Simulation Mode",
      "Test how a generated <cy>palette</c> looks in your level without "
      "manually editing every color channel.\n\n"
      "In <cg>Settings</c>, link your <cy>color channels</c> to palette slots. "
      "Then toggle the simulation with the <cg>play/stop</c> button.\n\n"
      "When the simulation starts, a <cy>backup</c> of all your used level "
      "colors is created. Linked channels are then replaced with the "
      "<cy>palette colors</c>. During the simulation you can freely modify "
      "<cg>opacity</c>, <cg>HSV</c> and other color settings to experiment "
      "in real time. When you stop, all colors are <cy>restored</c> to their "
      "original state, like <cg>nothing happened</c>.\n\n"
      "You can also start a simulation <cy>without linking</c> any color "
      "channel. "
      "This will still create a backup of all your colors, letting you freely "
      "experiment with your level and then restore everything back "
      "if you didn't like the changes.\n\n"
      "<cg>Modified Colors</c> — how many channels are currently "
      "replaced by palette colors.\n"
      "<cy>Saved Colors</c> — how many channels are backed up and will be "
      "restored on stop. This includes linked channels <cy>and</c> any other "
      "channel you modified during the simulation, even if they are not "
      "linked to a palette slot.\n\n"
      "You can also <cg>browse palettes</c> while the simulation is active "
      "to apply the changes to the new palette on the fly.",
      "OK")
      ->show();
}

void MainPopup::updateColorSprites(std::vector<std::string> colors) {
  CCArrayExt<CCMenuItemSpriteExtra *> colorButtons = m_colorButtons->asExt();
    int limit = getCurrentColorLimit();
    for (int i = 0; i < manager.MAX_COLORS; i++) {
        // scope: global (all slots) unless a single slot is selected
        bool inScope = m_singleHsvIndex < 0 || i == m_singleHsvIndex;
        bool active = m_hsvMode && inScope;
        bool overlay = active && m_hsvSplit;
        updateColorButton(colorButtons[i], i, limit, overlay);

    if (i < colors.size()) {
      ccColor3B original = cc3bFromHexString(colors.at(i)).unwrapOr(ccWHITE);
      ccHSVValue value = (m_singleHsvIndex >= 0) ? m_singleHsvValue : m_hsvValue;
      ccColor3B transformed = GameToolbox::transformColor(original, value);
      NineSlice *colorSpr = static_cast<NineSlice *>(colorButtons[i]->getNormalImage());
      colorSpr->setColor(active && !m_hsvSplit ? transformed : original);

      if (NineSlice *hsvSpr = static_cast<NineSlice *>(colorButtons[i]->getChildByID("hsv-color"))) {
        hsvSpr->setColor(transformed);
      }
    }
  }

  // sync visibility of the color menu with the color button
  handleHide(m_showColorMenu);
  m_colorsMenu->updateLayout();
}

void MainPopup::updateInfoLabel() {
  m_infoLabel->setVisible(m_isLoaded);
  if (!m_isLoaded) {
    m_infoLabel->setString("");
    return;
  }
  m_infoLabel->setString(fmt::format("Results: {} - {}",
                                     service.getPalettePool().currentItem + 1,
                                     service.getPoolSize())
                             .c_str());
}

void MainPopup::updateSimulationLabels() {
  m_simulationColorsLabel->setString(fmt::format("Modified Colors: {}", simulation.getModifiedColors()).c_str());
  m_simulationSavedLabel->setString(fmt::format("Saved Colors: {}", simulation.getSavedColors()).c_str());
  m_simulationSkippedLabel->setString(fmt::format("Skipped Colors: {}", simulation.getSkippedColors()).c_str());
}

void MainPopup::updateColorButton(CCMenuItemSpriteExtra *btn, int index, int limit, bool hsv) {
  bool isVisible = index < limit;

  if (isVisible) {
    updateLockButton(index, manager.isColorLocked(index));
    updateSingleHsvButton(index);

    float width = cropWidth / limit;
    btn->setNormalImage(SpriteBuilder::createColorSpr(btn, index, limit, width, 100.f));
    btn->setContentSize({width, 100.f});
    btn->updateSprite();

    // size and center the hsv overlay on the bottom half of the slot
    if (NineSlice *hsvSpr = static_cast<NineSlice *>(btn->getChildByID("hsv-color"))) {
      hsvSpr->setContentSize({width, 50.f});

      bool rotated = hsvSpr->getRotation() == 180.f;
      hsvSpr->setPosition({width / 2.f, rotated ? 50.f : 0.f});
      hsvSpr->setVisible(hsv);
    }

    btn->updateLayout();
  }
  btn->setVisible(isVisible);
}

void MainPopup::updateNavigationButtons() {
  bool hasMultipleItems = m_isLoaded && service.getPoolSize() > 1;
  m_prev->setVisible(hasMultipleItems);
  m_next->setVisible(hasMultipleItems);
}

void MainPopup::updateLockButton(int index, bool locked) {
  CCMenuItemSpriteExtra *color = m_colorButtons->asExt<CCMenuItemSpriteExtra *>()[index];
  CCMenuItemSpriteExtra *lockBtn = static_cast<CCMenuItemSpriteExtra *>(color->getChildByIDRecursive("lock"));
  int opacity = index < SettingsManager::get().getRequest().num_colors ? 255 : 100;

  lockBtn->setOpacity(opacity);
  const char *frame = locked ? SpriteBuilder::lockClosedSprName : SpriteBuilder::lockOpenSprName;
  static_cast<CCSprite *>(lockBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
}

void MainPopup::updateSingleHsvButton(int index) {
  if (index < 0 || index >= (int)m_singleHsvBtnState.size()) return;
  int active = index == m_singleHsvIndex ? 1 : 0;
  if (m_singleHsvBtnState[index] == active) return;
  m_singleHsvBtnState[index] = active;

  CCMenuItemSpriteExtra *color = m_colorButtons->asExt<CCMenuItemSpriteExtra *>()[index];
  CCMenuItemSpriteExtra *hsvBtn = static_cast<CCMenuItemSpriteExtra *>(color->getChildByIDRecursive("hsv"));
  if (!hsvBtn) return;
  if (CCSprite *spr = static_cast<CCSprite *>(hsvBtn->getNormalImage())) {
    spr->setColor(active ? ccColor3B{0, 255, 255} : ccWHITE);
  }
}

void MainPopup::updateSaveButton() {
  m_save->setVisible(m_isLoaded);
  m_save->setEnabled(m_isLoaded);
  if (auto menu = m_save->getParent()) {
    static_cast<CCMenu *>(menu)->updateLayout();
  }
  if (!m_isLoaded) return;

  bool isSaved = data.exists(manager.getCurrentPalette().id);
  if (isSaved != m_saveIsUpdate) {
    m_saveIsUpdate = isSaved;
    SpriteBuilder::setCircleButtonColor(m_save, isSaved, 0.8f);
  }
}

void MainPopup::onGradientToggle(CCObject *) {
  manager.toggleGradient();
}

void MainPopup::toggleGradient() {
  manager.toggleGradient();
  syncGradientToggler();
}

void MainPopup::updateNameInput() {
  if (!m_isLoaded) {
    m_nameInput->setString("Palette name");
    return;
  }
  std::string name = manager.getCurrentPalette().name;
  m_nameInput->setString(name.empty() ? "Palette name" : name.c_str());
}

void MainPopup::updateTestButton() {
  CCSprite *testSpr = static_cast<CCSprite *>(m_test->getNormalImage());

  const char *frame = simulation.isActive() ? SpriteBuilder::stopEditorBtnSprName : SpriteBuilder::playEditorBtnSprName;
  testSpr->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
}

void MainPopup::updateHistoryButton() {
  bool hasHistory = !data.getHistory().empty();
  if (m_historyBtn->isVisible() == hasHistory) return;

  m_historyBtn->setVisible(hasHistory);
  m_historyBtn->setEnabled(hasHistory);
  if (auto menu = m_historyBtn->getParent()) {
    static_cast<CCMenu *>(menu)->updateLayout();
  }
}

void MainPopup::updateUI() {
  updateInfoLabel();
  updateSaveButton();
  updateHistoryButton();
  updateNameInput();
  updateNavigationButtons();
  m_optsBar->updateLayout();
  updateTestButton();
  updateSimulationLabels();
}

void MainPopup::handleReset() {
  m_isLoaded = false;
  manager.resetPalettePool();
  manager.clearLoaded();
  manager.resetLocks();

  // reset HSV modes and values
  resetHsvState(true);

  // clear setups first so stopping the simulation restores every channel, skipped ones included
  simulation.clearSettings();
  if (simulation.isActive()) {
    simulation.toggleSimulation();
    Notification::create("Simulation mode stopped, original colors restored", NotificationIcon::Info)->show();
  }

  updateHsvLayout();
  SpriteBuilder::setCircleButtonColor(m_hsvBtn, m_hsvMode);
  SpriteBuilder::setCircleButtonColor(m_hsvSplitBtn, false, 0.6f);
  updateColorSprites(manager.getCurrentPalette().colors);
  updateUI();
}

void MainPopup::handleHide(bool show) {
  CCArrayExt<CCMenuItemSpriteExtra *> colorButtons = m_colorButtons->asExt();
  int colors = getCurrentColorLimit();
  for (int i = 0; i < colors; i++) {
    CCMenu *menu = static_cast<CCMenu *>(colorButtons[i]->getChildByID("menu"));
    if (menu) menu->setVisible(show);
  }
}

int MainPopup::getCurrentColorLimit() {
  int currentIndex = service.getPalettePool().currentItem;
  int loadedColors = manager.m_loadedPalettes.size();
  bool isCustomPalette = currentIndex >= service.getPalettePool().totalItems && loadedColors > 0;

  /* since loaded palettes are always at the end of the pool, if the current
  index is greater than the total items in the pool, it means that we're in a
  loaded palette and we should iterate colors from palette size instead of
  requested colors */
  int limit = isCustomPalette ? manager.getCurrentPalette().colors.size() : manager.getRequest().num_colors;
  return limit;
}

void MainPopup::syncGradientToggler() {
  m_gradientToggler->toggle(manager.isGradientActive());
}

bool MainPopup::hasModalOpen() const {
  auto* scene = CCDirector::get()->getRunningScene();
  return scene && scene->getChildByType<FLAlertLayer>(1) != nullptr;
}
