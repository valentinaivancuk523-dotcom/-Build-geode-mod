#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(CustomMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto btnSprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png",
            1.0f,
            CircleBaseColor::Green,
            CircleBaseSize::Medium
        );

        auto customBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(CustomMenuLayer::onCustomButton)
        );
        customBtn->setID("custom-greeting-button"_spr);

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(customBtn);
            menu->updateLayout();
        }

        return true;
    }

    void onCustomButton(CCObject*) {
        auto title = Mod::get()->getSettingValue<std::string>("popup-title");
        auto message = Mod::get()->getSettingValue<std::string>("popup-message");
        FLAlertLayer::create(title.c_str(), message.c_str(), "OK")->show();
    }
};
