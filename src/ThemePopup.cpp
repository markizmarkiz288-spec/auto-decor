#include "ThemePopup.hpp"
#include "Apply.hpp"
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

bool ThemePopup::init() {
    if (!Popup::init(300.f, 220.f)) return false;
    this->setTitle("Auto Deco");

    for (size_t i = 0; i < THEMES.size(); ++i) {
        auto spr = ButtonSprite::create(THEMES[i].name, "goldFont.fnt", "GJ_button_01.png", 0.8f);
        spr->setScale(0.8f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ThemePopup::onTheme));
        btn->setTag(static_cast<int>(i));

        float col = (i % 2 == 0) ? -70.f : 70.f;
        float row = 55.f - static_cast<float>(i / 2) * 42.f;
        m_buttonMenu->addChildAtPosition(btn, Anchor::Center, {col, row - 10.f});
    }
    return true;
}

void ThemePopup::onTheme(CCObject* sender) {
    auto idx = static_cast<size_t>(static_cast<CCNode*>(sender)->getTag());
    if (idx >= THEMES.size()) return;

    if (applyTheme(THEMES[idx])) {
        Notification::create(
            std::string("Applied theme: ") + THEMES[idx].name,
            NotificationIcon::Success
        )->show();
        this->onClose(nullptr);
    } else {
        Notification::create("Open the level editor first", NotificationIcon::Error)->show();
    }
}

ThemePopup* ThemePopup::create() {
    auto ret = new ThemePopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
