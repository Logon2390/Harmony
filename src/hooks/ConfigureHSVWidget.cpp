#include "../builders/SpriteBuilder.hpp"
#include "../ui/HsvWidgetHost.hpp"
#include <Geode/modify/ConfigureHSVWidget.hpp>

using namespace geode::prelude;

class $modify(MyConfigureHSVWidget, ConfigureHSVWidget) {
  bool init(ccHSVValue hsv, bool noBackground, bool addInputs) {
    if (!ConfigureHSVWidget::init(hsv, noBackground, addInputs))
      return false;

    auto menu = typeinfo_cast<CCMenu *>(this->getChildByID("button-menu"));
    auto resetBtn = menu ? typeinfo_cast<CCMenuItemSpriteExtra *>(
                               menu->getChildByID("reset-button")) : nullptr;
    if (!menu || !resetBtn) return true;

    auto applySpr = CircleButtonSprite::create(
        CCSprite::createWithSpriteFrameName(SpriteBuilder::magicIconSprName),
        CircleBaseColor::Green, CircleBaseSize::Tiny);
    auto applyBtn = CCMenuItemSpriteExtra::create(
        applySpr, this, menu_selector(MyConfigureHSVWidget::onApplyHsv));
    applyBtn->setID("harmony-hsv-apply"_spr);
    applyBtn->setVisible(false);

    applyBtn->setPosition(resetBtn->getPosition() + ccp(0.f, -35.f));
    menu->addChild(applyBtn);
    return true;
  }

  void onApplyHsv(CCObject *) {
    if (auto host = typeinfo_cast<HsvWidgetHost *>(this->m_delegate)) {
      host->onHsvApplyRequested();
    }
  }
};
