#include "SimulationOverlay.hpp"
#include "../builders/SpriteBuilder.hpp"
#include "../managers/KeybindManager.hpp"

SimulationOverlay *SimulationOverlay::create(bool isLiveColorsEnabled, float positionY) {
  auto overlay = new SimulationOverlay();
  if (overlay->init(isLiveColorsEnabled, positionY)) {
    overlay->autorelease();
    return overlay;
  }
  delete overlay;
  return nullptr;
}

SimulationOverlay::~SimulationOverlay() {
  KeybindManager::get().clearOverlayActions();
}

void SimulationOverlay::onToggleVisibility() {
  m_menu->setEnabled(simulation.shouldDisplayOverlay());
  this->setVisible(simulation.shouldDisplayOverlay());

  if (!simulation.isActive()) {
    m_hsvMode = false;
    simulation.setHsvActive(false);
    resetHsvWidget();
    if (m_hsvWidget) m_hsvWidget->setVisible(false);
  }

  refresh();
}

void SimulationOverlay::refresh() { updateUI(); }

bool SimulationOverlay::init(bool isLiveColorsEnabled, float positionY) {
  if (!this->initWithFile(SpriteBuilder::backgroundSmallSprName,{0.0f, 0.0f, 40.0f, 40.0f}, {})) return false;

  auto winSize = CCDirector::sharedDirector()->getWinSize();
  float offsetY = isLiveColorsEnabled ? positionY + 45.f : positionY + 30.f;

  this->setPosition({winSize.width / 2.f, offsetY});
  this->setContentSize({width, height});
  this->setColor({0, 0, 0});
  this->setOpacity(150);
  this->setVisible(false);
  this->setID("simulation-overlay"_spr);

  m_menu = CCMenu::create();
  m_menu->setContentSize({width, height});
  this->addChildAtPosition(m_menu, Anchor::Center);

  m_next = CCMenuItemSpriteExtra::create(
      SpriteBuilder::createArrow(ArrowSprite::Pink, true, 0.3f), this,
      menu_selector(SimulationOverlay::onNext));
  m_next->setVisible(false);
  m_menu->addChildAtPosition(m_next, Anchor::Right, ccp(-10.f, 0.f));

  m_prev = CCMenuItemSpriteExtra::create(
      SpriteBuilder::createArrow(ArrowSprite::Pink, false, 0.3f), this,
      menu_selector(SimulationOverlay::onPrev));
  m_prev->setVisible(false);
  m_menu->addChildAtPosition(m_prev, Anchor::Right, ccp(-25.f, 0.f));

  m_label = CCLabelBMFont::create("", SpriteBuilder::bigFontName);
  m_label->setScale(0.3f);
  m_label->setAnchorPoint({0.f, 0.5f});
  this->addChildAtPosition(m_label, Anchor::Left, ccp(5.f, 0.f));

  auto hsvBtnSpr = CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png");
  hsvBtnSpr->setScale(0.3f);
  m_hsvBtn = CCMenuItemSpriteExtra::create(hsvBtnSpr, this, menu_selector(SimulationOverlay::onHsvToggle));
  m_menu->addChildAtPosition(m_hsvBtn, Anchor::Left, ccp(65.f, 0.f));

  auto shuffleSpr = EditorButtonSprite::create(CCSprite::createWithSpriteFrameName("shuffle.png"_spr), EditorBaseColor::LightBlue);
  shuffleSpr->setScale(0.35f);

  auto visibilitySpr = EditorButtonSprite::create(CCSprite::createWithSpriteFrameName(SpriteBuilder::hideSprName), EditorBaseColor::DarkGray);
  visibilitySpr->setScale(0.35f);

  m_shuffleBtn = CCMenuItemSpriteExtra::create(shuffleSpr, this, menu_selector(SimulationOverlay::onShuffle));
  m_menu->addChildAtPosition(m_shuffleBtn, Anchor::Left, ccp(85.f, 0.f));

  m_visibilityBtn = CCMenuItemSpriteExtra::create(visibilitySpr, this, menu_selector(SimulationOverlay::onVisibilityToggle));
  m_menu->addChildAtPosition(m_visibilityBtn, Anchor::Left, ccp(105.f, 0.f));

  // HSV widget, hidden until the HSV button is toggled
  createHsvWidget(this, Anchor::BottomLeft, ccp(70.f, 70.f));
  m_hsvWidget->setScale(0.5f);


  m_colors = CCNode::create();
  m_colors->setAnchorPoint(ccp(0.f, 0.5f));
  m_colors->setContentSize({width - 140.f, height});
  m_colors->setLayout(RowLayout::create()
                          ->setGap(1.f)
                          ->setAxisAlignment(AxisAlignment::Start)
                          ->setCrossAxisLineAlignment(AxisAlignment::Center)
                          ->setCrossAxisOverflow(false)
                          ->setAutoScale(false));

  this->addChildAtPosition(m_colors, Anchor::Center, ccp(-30.f, 0.f));
  m_colorSprites = CCArray::createWithCapacity(settings.MAX_COLORS);
  m_selectSprites = CCArray::createWithCapacity(settings.MAX_COLORS);

  for (int i = 0; i < settings.MAX_COLORS; i++) {
    CCSprite *colorSpr = CCSprite::createWithSpriteFrameName(SpriteBuilder::colorBtnSprName);
    m_colorSprites->addObject(colorSpr);
    colorSpr->setVisible(false);
    colorSpr->setScale(0.3f);
    m_colors->addChild(colorSpr);

    // marker shown on slots that are linked to at least one color channel;
    CCSprite *selectSpr = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
    colorSpr->addChildAtPosition(selectSpr, Anchor::Center);
    selectSpr->setScale(colorSpr->getContentSize().width * 1.2f / selectSpr->getContentSize().width);
    selectSpr->setVisible(false);
    m_selectSprites->addObject(selectSpr);
  }

  m_toggleHandle = SimulationToggledEvent().listen([this]() {
    this->onToggleVisibility();
  });
  m_colorSettingsHandle = SimulationColorSettingsChangedEvent().listen([this]() {
    this->refresh();
  });
  m_paletteHandle = PaletteChangedEvent().listen([this]() {
    this->refresh();
  });

  KeybindManager::get().setOverlayActions(
      [this]() {
        if (isVisible() && service.getPoolSize() > 1) onNext(nullptr);
      },
      [this]() {
        if (isVisible() && service.getPoolSize() > 1) onPrev(nullptr);
      },
      [this]() {
        if (isVisible() && service.getPoolSize() > 0) onShuffle(nullptr);
      });

  updateUI();
  m_menu->updateLayout();
  m_colors->updateLayout();
  return true;
}

void SimulationOverlay::onNext(CCObject *) {
  settings.getNextPalette();
  simulation.replace();
  updateUI();
}

void SimulationOverlay::onPrev(CCObject *) {
  settings.getPrevPalette();
  simulation.replace();
  updateUI();
}

void SimulationOverlay::updateUI() {
  updateNavigationButtons();
  updateInfoLabel();
  updatePalettePreview();
}

void SimulationOverlay::onShuffle(CCObject *) {
  settings.shufflePalette();
  simulation.replace();
  updatePalettePreview();
}

void SimulationOverlay::onVisibilityToggle(CCObject *) {
  this->setOpacity(m_isHidden ? 150 : 50);
  m_shuffleBtn->setOpacity(m_isHidden ? 255 : 50);
  m_next->setOpacity(m_isHidden ? 255 : 50);
  m_prev->setOpacity(m_isHidden ? 255 : 50);
  m_label->setOpacity(m_isHidden ? 255 : 50);
  if (m_hsvBtn) m_hsvBtn->setOpacity(m_isHidden ? 255 : 50);

  m_isHidden = !m_isHidden;
}

void SimulationOverlay::onHsvToggle(CCObject *) {
  m_hsvMode = !m_hsvMode;
  if (m_hsvWidget) m_hsvWidget->setVisible(m_hsvMode);
  if (m_hsvMode) simulation.setHsvActive(true);
}

void SimulationOverlay::onHsvValueChanged(const ccHSVValue &value) {
  simulation.setHsvValue(value);
  simulation.replace();
}

void SimulationOverlay::updateNavigationButtons() {
  int totalItems = service.getPoolSize();
  bool hasItems = totalItems > 1;

  m_prev->setVisible(hasItems);
  m_next->setVisible(hasItems);
  m_prev->setEnabled(hasItems);
  m_next->setEnabled(hasItems);
}

void SimulationOverlay::updateInfoLabel() {
  m_label->setString(fmt::format("P: {} - {}",
                                 service.getPalettePool().currentItem + 1,
                                 service.getPoolSize())
                         .c_str());
}

void SimulationOverlay::updatePalettePreview() {
  auto colorsSprites = m_colorSprites->asExt<CCSprite *>();
  auto selectSprites = m_selectSprites->asExt<CCSprite *>();
  auto colors = settings.getCurrentPalette().colors;
  int paletteSize = colors.size();

  // indexes linked to at least one color channel
  std::unordered_set<int> linked;
  for (auto& [colorID, colorIndex] : simulation.getColorSettings()) {
    linked.insert(colorIndex);
  }

  for (int i = 0; i < settings.MAX_COLORS; i++) {
    if (i < paletteSize) {
      colorsSprites[i]->setColor(cc3bFromHexString(colors[i]).unwrapOr(ccWHITE));
      colorsSprites[i]->setVisible(true);
      selectSprites[i]->setVisible(linked.contains(i));
    } else {
      colorsSprites[i]->setVisible(false);
      selectSprites[i]->setVisible(false);
    }
  }
  m_colors->updateLayout();
}