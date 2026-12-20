#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_safeMode = true;
    bool g_noclip = false;
    bool g_autoComplete = false;
    int g_speedIndex = 0;

    constexpr float kSpeeds[] = { 1.0f, 0.5f, 0.75f, 1.5f, 2.0f };
    constexpr const char* kSpeedLabels[] = {
        "Speed: 1.0x", "Speed: 0.5x", "Speed: 0.75x", "Speed: 1.5x", "Speed: 2.0x"
    };

    void applySpeed() {
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(kSpeeds[g_speedIndex]);
    }
}

class MiniModMenu : public CCLayerColor {
protected:
    ButtonSprite* m_speedSprite = nullptr;

    CCMenuItemToggler* makeToggle(
        CCMenu* menu,
        const char* labelText,
        bool initialState,
        SEL_MenuHandler callback,
        float y
    ) {
        auto offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        auto onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
        offSpr->setScale(0.75f);
        onSpr->setScale(0.75f);

        auto toggle = CCMenuItemToggler::create(offSpr, onSpr, this, callback);
        toggle->toggle(initialState);
        toggle->setPosition({ -105.f, y });
        menu->addChild(toggle);

        auto label = CCLabelBMFont::create(labelText, "bigFont.fnt");
        label->setScale(0.45f);
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition({ -82.f, y });
        menu->addChild(label);

        return toggle;
    }

    bool init() override {
        if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150))) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({ 310.f, 245.f });
        bg->setPosition(winSize / 2.f);
        this->addChild(bg);

        auto title = CCLabelBMFont::create("Mini Mod Menu", "goldFont.fnt");
        title->setScale(0.75f);
        title->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 98.f });
        this->addChild(title);

        auto menu = CCMenu::create();
        menu->setPosition(winSize / 2.f);
        menu->setTouchPriority(-500);
        this->addChild(menu);

        // Close button
        auto closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        closeSpr->setScale(0.8f);
        auto closeBtn = CCMenuItemSpriteExtra::create(
            closeSpr, this, menu_selector(MiniModMenu::onClose)
        );
        closeBtn->setPosition({ -145.f, 112.f });
        menu->addChild(closeBtn);

        // Toggles
        this->makeToggle(menu, "Safe Mode (No Save)", g_safeMode,
            menu_selector(MiniModMenu::onToggleSafeMode), 55.f);
        this->makeToggle(menu, "Noclip", g_noclip,
            menu_selector(MiniModMenu::onToggleNoclip), 22.f);
        this->makeToggle(menu, "Auto Complete", g_autoComplete,
            menu_selector(MiniModMenu::onToggleAutoComplete), -11.f);

        // Speed cycle button
        m_speedSprite = ButtonSprite::create(kSpeedLabels[g_speedIndex], "goldFont.fnt", "GJ_button_01.png", 0.7f);
        auto speedBtn = CCMenuItemSpriteExtra::create(
            m_speedSprite, this, menu_selector(MiniModMenu::onCycleSpeed)
        );
        speedBtn->setPosition({ 0.f, -52.f });
        menu->addChild(speedBtn);

        // Instant complete button
        auto completeSpr = ButtonSprite::create("Complete Level", "goldFont.fnt", "GJ_button_02.png", 0.7f);
        auto completeBtn = CCMenuItemSpriteExtra::create(
            completeSpr, this, menu_selector(MiniModMenu::onCompleteNow)
        );
        completeBtn->setPosition({ 0.f, -92.f });
        menu->addChild(completeBtn);

        this->setKeypadEnabled(true);
        return true;
    }

    void onToggleSafeMode(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        g_safeMode = !toggle->isToggled();
        if (auto pl = PlayLayer::get()) {
            pl->m_isTestMode = g_safeMode;
        }
    }

    void onToggleNoclip(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        g_noclip = !toggle->isToggled();
    }

    void onToggleAutoComplete(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        g_autoComplete = !toggle->isToggled();
    }

    void onCycleSpeed(CCObject*) {
        g_speedIndex = (g_speedIndex + 1) % 5;
        applySpeed();
        if (m_speedSprite) {
            m_speedSprite->setString(kSpeedLabels[g_speedIndex]);
        }
    }

    void onCompleteNow(CCObject*) {
        auto pl = PlayLayer::get();
        if (!pl) {
            FLAlertLayer::create("Mini Mod Menu", "Enter a level first!", "OK")->show();
            return;
        }
        if (g_safeMode) {
            pl->m_isTestMode = true;
        }
        this->removeFromParentAndCleanup(true);
        pl->levelComplete();
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }

    void keyBackClicked() override {
        this->removeFromParentAndCleanup(true);
    }

public:
    static MiniModMenu* create() {
        auto ret = new MiniModMenu();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    static void show() {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        if (!scene) return;
        if (scene->getChildByID("mini-mod-menu"_spr)) return;
        auto layer = MiniModMenu::create();
        layer->setID("mini-mod-menu"_spr);
        scene->addChild(layer, 1000);
    }
};

class $modify(ModMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto btnSprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png",
            1.0f,
            CircleBaseColor::Green,
            CircleBaseSize::Medium
        );

        auto customBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(ModMenuLayer::onOpenModMenu)
        );
        customBtn->setID("mini-mod-menu-btn"_spr);

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(customBtn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenModMenu(CCObject*) {
        MiniModMenu::show();
    }
};

class $modify(ModPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto btnSprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png",
            1.0f,
            CircleBaseColor::Green,
            CircleBaseSize::Small
        );

        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(ModPauseLayer::onOpenModMenu)
        );
        btn->setID("mini-mod-menu-pause-btn"_spr);

        if (auto menu = this->getChildByID("right-button-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto fallback = CCMenu::create();
            fallback->setPosition({ winSize.width - 35.f, 35.f });
            fallback->addChild(btn);
            this->addChild(fallback);
        }
    }

    void onOpenModMenu(CCObject*) {
        MiniModMenu::show();
    }
};

class $modify(ModPlayLayer, PlayLayer) {
    void resetLevel() {
        if (g_safeMode) {
            m_isTestMode = true;
        }
        PlayLayer::resetLevel();
        applySpeed();
        if (g_autoComplete) {
            if (g_safeMode) {
                m_isTestMode = true;
            }
            this->levelComplete();
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (g_noclip && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        if (g_safeMode) {
            bool wasTest = m_isTestMode;
            m_isTestMode = true;
            PlayLayer::levelComplete();
            m_isTestMode = wasTest;
            return;
        }
        PlayLayer::levelComplete();
    }
};
