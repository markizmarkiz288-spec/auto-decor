#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include "ThemePopup.hpp"

using namespace geode::prelude;

class $modify(AutoDecoPause, EditorPauseLayer) {
    void customSetup() {
        EditorPauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();

        auto spr = ButtonSprite::create("Auto Deco", "goldFont.fnt", "GJ_button_04.png", 0.7f);
        spr->setScale(0.8f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(AutoDecoPause::onAutoDeco));
        btn->setID("auto-deco-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("auto-deco-menu"_spr);
        menu->setPosition({winSize.width - 70.f, 30.f});
        menu->addChild(btn);
        this->addChild(menu);
    }

    void onAutoDeco(CCObject*) {
        if (auto popup = ThemePopup::create()) popup->show();
    }
};
