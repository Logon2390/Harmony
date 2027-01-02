#include "HistoryPopup.hpp"
#include "../builders/SpriteBuilder.hpp"
#include "../utils/ColorUtils.hpp"
#include "../utils/Formatters.hpp"

HistoryPopup *HistoryPopup::create() {
  auto popup = new HistoryPopup();
  if (popup->init()) {
    popup->autorelease();
    return popup;
  }
  delete popup;
  return nullptr;
}

bool HistoryPopup::init() {
  if (!Popup::init(width, 260.f)) return false;
  this->setTitle("History");

  auto clearIcon = CCSprite::createWithSpriteFrameName(SpriteBuilder::editDelBtnSprName);
  auto clearSpr = IconButtonSprite::create(
      SpriteBuilder::redButtonSprName, clearIcon, "Clear history", SpriteBuilder::bigFontName);

  constexpr float clearScale = 0.7f;
  m_clearBtn = CCMenuItemSpriteExtra::create(clearSpr, this, menu_selector(HistoryPopup::onClear));
  m_clearBtn->setScale(clearScale);
  m_clearBtn->m_baseScale = clearScale;
  m_clearBtn->m_scaleMultiplier = 1.1f;
  m_clearBtn->setAnchorPoint({1.f, 0.f});
  m_buttonMenu->addChildAtPosition(m_clearBtn, Anchor::BottomRight, ccp(-cornerMargin, cornerMargin));

  buildList();
  this->schedule(schedule_selector(HistoryPopup::updateVisibleRows));
  return true;
}

void HistoryPopup::buildList() {
  if (m_layer) {
    m_layer->removeFromParent();
    m_layer = nullptr;
  }
  if (m_scrollbar) {
    m_scrollbar->removeFromParent();
    m_scrollbar = nullptr;
  }
  if (m_emptyLabel) {
    m_emptyLabel->removeFromParent();
    m_emptyLabel = nullptr;
  }
  m_rows.clear();

  m_items = m_manager.getHistory();
  if (m_clearBtn) {
    m_clearBtn->setVisible(!m_items.empty());
    m_clearBtn->setEnabled(!m_items.empty());
  }

  if (m_items.empty()) {
    m_emptyLabel = CCLabelBMFont::create("No generated palettes yet!", SpriteBuilder::goldFontName);
    m_emptyLabel->setScale(0.7f);
    m_mainLayer->addChildAtPosition(m_emptyLabel, Anchor::Center);
    return;
  }

  m_contentHeight = std::max(viewHeight, m_items.size() * rowStep + 4.f);

  m_layer = ScrollLayer::create({contentWidth, viewHeight}, true, true);
  m_layer->setZOrder(2);
  m_layer->m_contentLayer->setContentSize({contentWidth, m_contentHeight});
  m_mainLayer->addChildAtPosition(m_layer, Anchor::Center, ccp(0.f, viewOffsetY));

  m_scrollbar = Scrollbar::create(m_layer);
  m_mainLayer->addChildAtPosition(m_scrollbar, Anchor::Right, ccp(-cornerMargin, viewOffsetY));

  m_layer->scrollToTop();
  updateVisibleRows(0.f);
}

// rows are created only for the visible window; scrolling swaps them in and out
void HistoryPopup::updateVisibleRows(float) {
  if (!m_layer || m_items.empty()) return;

  const float offset = m_layer->getScrollFromTop();
  constexpr int buffer = 1;

  int first = std::max(0, static_cast<int>(offset / rowStep) - buffer);
  int last = std::min(static_cast<int>(m_items.size()) - 1,
                      static_cast<int>((offset + viewHeight) / rowStep) + buffer);

  for (auto it = m_rows.begin(); it != m_rows.end();) {
    if (it->first < first || it->first > last) {
      it->second->removeFromParent();
      it = m_rows.erase(it);
    } else {
      ++it;
    }
  }

  for (int i = first; i <= last; ++i) {
    if (m_rows.contains(i)) continue;

    auto row = createRow(m_items[i], i);
    row->setPosition({contentWidth / 2.f, m_contentHeight - rowHeight / 2.f - i * rowStep});
    m_layer->m_contentLayer->addChild(row);
    m_rows[i] = row;
  }
}

void HistoryPopup::onClear(CCObject *) {
  geode::createQuickPopup(
      "Clear history",
      "Are you sure you want to clear all generated palette history? This cannot be undone.",
      "Cancel", "Clear", [this](auto, bool btn2) {
        if (!btn2) return;
        m_manager.clearHistory();
        onHistoryCleared();
        buildList();
        Notification::create("History cleared", NotificationIcon::Success)->show();
      });
}

CCMenuItemSpriteExtra *HistoryPopup::createRowButton(
    const char *text, const char *iconSpr, bool enabled, cocos2d::SEL_MenuHandler selector) {
  auto icon = CCSprite::createWithSpriteFrameName(iconSpr);
  auto spr = IconButtonSprite::create(rowButtonBg(enabled), icon, text, SpriteBuilder::bigFontName);
  auto btn = CCMenuItemSpriteExtra::create(spr, this, selector);
  btn->setScale(0.5f);
  btn->m_baseScale = 0.5f;
  btn->m_scaleMultiplier = 1.1f;
  btn->setEnabled(enabled);
  return btn;
}

void HistoryPopup::setRowButtonState(CCMenuItemSpriteExtra *btn, const char *text, bool enabled) {
  if (auto spr = typeinfo_cast<IconButtonSprite *>(btn->getNormalImage())) {
    spr->setString(text);
    spr->setBG(rowButtonBg(enabled), false);
    btn->updateSprite();
  }
  btn->setEnabled(enabled);
  if (auto menu = btn->getParent()) {
    static_cast<CCMenu *>(menu)->updateLayout();
  }
}

const PaletteHistoryEntry *HistoryPopup::entryFromButton(CCMenuItemSpriteExtra *btn) const {
  auto menu = static_cast<CCMenu *>(btn->getParent());
  int index = menu ? menu->getTag() : -1;
  if (index < 0 || index >= static_cast<int>(m_items.size())) return nullptr;

  auto &entry = m_items.at(index);
  return entry.id.empty() ? nullptr : &entry;
}

CCNode *HistoryPopup::createRow(const PaletteHistoryEntry &entry, int index) {
  auto bg = NineSlice::create(SpriteBuilder::backgroundSprName, {0.0f, 0.0f, 80.0f, 80.0f});
  bg->setContentSize({350.f, rowHeight});
  bg->setColor(ccBLACK);
  bg->setOpacity(75);

  auto dateLabel = CCLabelBMFont::create(
      formatRelativeTime(entry.createdAt).c_str(), SpriteBuilder::goldFontName);
  dateLabel->setScale(0.25f);
  dateLabel->setAnchorPoint({1.f, 0.5f});
  bg->addChildAtPosition(dateLabel, Anchor::TopRight, ccp(-8.f, -8.f));

  auto colors = CCMenu::create();
  colors->setContentSize({240.f, 20.f});
  colors->setAnchorPoint({1.f, 0.5f});
  colors->setLayout(RowLayout::create()
                        ->setGap(2.f)
                        ->setAxisAlignment(AxisAlignment::End)
                        ->setCrossAxisAlignment(AxisAlignment::End)
                        ->setGrowCrossAxis(true)
                        ->setCrossAxisOverflow(false)
                        ->setAutoScale(false));
  bg->addChildAtPosition(colors, Anchor::TopRight, ccp(-8.f, -23.f));

  for (const auto &hex : entry.colors) {
    auto color = CCSprite::createWithSpriteFrameName(SpriteBuilder::colorBtnSprName);
    color->setColor(cc3bFromHexString(hex).unwrapOr(ccWHITE));

    auto colorBtn = CCMenuItemSpriteExtra::create(color, this, menu_selector(HistoryPopup::onColorSelect));
    colorBtn->setScale(0.4f);
    colorBtn->m_baseScale = 0.4f;
    colors->addChild(colorBtn);
  }
  colors->updateLayout();

  bool isSaved = !entry.id.empty() && m_manager.exists(entry.id);
  bool isLoaded = !entry.id.empty() && m_settings.isLoaded(entry.id);

  auto saveBtn = createRowButton(isSaved ? "Saved" : "Save", SpriteBuilder::saveIconSprName,
                                 !isSaved, menu_selector(HistoryPopup::onSave));
  auto loadBtn = createRowButton(isLoaded ? "Loaded" : "Load", SpriteBuilder::downloadIconSprName,
                                 !isLoaded, menu_selector(HistoryPopup::onLoad));

  auto buttons = CCMenu::create();
  buttons->setTag(index);
  buttons->setAnchorPoint({0.f, 0.5f});
  buttons->setContentSize({130.f, 24.f});
  buttons->setLayout(RowLayout::create()
                         ->setGap(4.f)
                         ->setAxisAlignment(AxisAlignment::Start)
                         ->setCrossAxisOverflow(false)
                         ->setAutoScale(false));
  buttons->addChild(saveBtn);
  buttons->addChild(loadBtn);
  buttons->updateLayout();
  bg->addChildAtPosition(buttons, Anchor::Left, ccp(6.f, 0.f));

  return bg;
}

void HistoryPopup::onColorSelect(CCObject *sender) {
  auto colorBtn = static_cast<CCMenuItemSpriteExtra *>(sender);
  auto colorSpr = static_cast<CCSprite *>(colorBtn->getNormalImage());
  ColorUtils::get().copyColor(colorSpr->getColor(), sender);
}

void HistoryPopup::onSave(CCObject *sender) {
  auto btn = static_cast<CCMenuItemSpriteExtra *>(sender);
  const auto *entry = entryFromButton(btn);
  if (!entry || m_manager.exists(entry->id)) return;

  SavedPalette palette{entry->id, entry->colors, "Palette name", false};
  m_manager.create(palette, "Palette name", false);

  setRowButtonState(btn, "Saved", false);
  Notification::create("Palette saved", NotificationIcon::Success)->show();
}

void HistoryPopup::onLoad(CCObject *sender) {
  auto btn = static_cast<CCMenuItemSpriteExtra *>(sender);
  const auto *entry = entryFromButton(btn);
  if (!entry || m_settings.isLoaded(entry->id)) return;

  m_settings.addPalette(SavedPalette{entry->id, entry->colors, "Palette name", false});

  setRowButtonState(btn, "Loaded", false);
  Notification::create("Palette loaded", NotificationIcon::Success)->show();
  onLoadPalette();
}

const char *HistoryPopup::rowButtonBg(bool enabled) {
  return enabled ? SpriteBuilder::greenButtonSprName : SpriteBuilder::cyanButtonSprName;
}
