#pragma once

using namespace geode::prelude;

enum class ArrowSprite {
    Green,
    Cyan,
    Pink,
};

namespace SpriteBuilder {
    constexpr const char *bigFontName = "bigFont.fnt";
    constexpr const char *goldFontName = "goldFont.fnt";
    constexpr const char* arrow1SprName = "GJ_arrow_01_001.png";
    constexpr const char* arrow2SprName = "GJ_arrow_02_001.png";
    constexpr const char* arrow3SprName = "GJ_arrow_03_001.png";
    constexpr const char *infoIconName = "GJ_infoIcon_001.png";
    constexpr const char *backgroundSprName = "square02b_001.png";
    constexpr const char *backgroundSmallSprName = "square02b_small.png";
    constexpr const char *squareSprName = "square.png";
    constexpr const char *hideSprName = "hideBtn_001.png";
    constexpr const char *helpBtnSprName = "GJ_helpBtn_001.png";
    constexpr const char *optionsBtnSprName = "GJ_optionsBtn_001.png";
    constexpr const char *stopEditorBtnSprName = "GJ_stopEditorBtn_001.png";
    constexpr const char *playEditorBtnSprName = "GJ_playEditorBtn_001.png";
    constexpr const char *folderBtnSprName = "gj_folderBtn_001.png";
    constexpr const char *saveIconSprName = "GJ_sSaveIcon_001.png";
    constexpr const char *recentIconSprName = "GJ_sRecentIcon_001.png";
    constexpr const char *editDelBtnSprName = "edit_delBtn_001.png";
    constexpr const char *downloadIconSprName = "GJ_sDownloadIcon_001.png";
    constexpr const char *redButtonSprName = "GJ_button_06.png";
    constexpr const char *greenButtonSprName = "GJ_button_01.png";
    constexpr const char *cyanButtonSprName = "GJ_button_02.png";
    constexpr const char *magicIconSprName = "GJ_sMagicIcon_001.png";
    constexpr const char *checkOffSprName = "GJ_checkOff_001.png";
    constexpr const char *checkOnSprName = "GJ_checkOn_001.png";
    constexpr const char *lockOpenSprName = "GJ_lock_open_001.png";
    constexpr const char *lockClosedSprName = "GJ_lock_001.png";
    constexpr const char *resetBtnSprName = "GJ_resetBtn_001.png";
    constexpr const char *heartOffSprName = "gj_heartOff_001.png";
    constexpr const char *heartOnSprName = "gj_heartOn_001.png";
    constexpr const char *inUseBtnSprName = "GJ_selectSongOnBtn_001.png";
    constexpr const char *useBtnSprName = "GJ_selectSongBtn_001.png";
    constexpr const char *circleSprName = "circle.png";
    constexpr const char *swapBtnSprName = "GJ_sortIcon_001.png";
    constexpr const char *colorBtnSprName = "GJ_colorBtn_001.png";
    constexpr const char *hsvBtnSprName = "GJ_hsvBtn_001.png";
    constexpr const char *onHsvBtnSprName = "GJ_hsv2Btn_001.png";
    constexpr const char *extendedIconSprName = "GJ_extendedIcon_001.png";
    const char* formatArrowSpriteName(ArrowSprite sprite);
    CCSprite *createArrow(ArrowSprite sprite, bool flipped = false, float scale = 0.6f);
    NineSlice *createColorSpr(CCMenuItemSpriteExtra *btn, int index, int limit, float width = 0.f,float height = 0.f);
    void setCircleButtonColor(CCMenuItemSpriteExtra *btn, bool active, float topScale = 1.f);
}