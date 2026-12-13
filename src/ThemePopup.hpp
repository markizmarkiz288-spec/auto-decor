#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

class ThemePopup : public geode::Popup {
protected:
    bool init();
    void onTheme(cocos2d::CCObject* sender);

public:
    static ThemePopup* create();
};
