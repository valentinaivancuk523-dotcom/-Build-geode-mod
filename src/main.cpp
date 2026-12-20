#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_safeMode = true;
    bool g_noclip = false;
    bool g_autoBot = false;
    bool g_autoComplete = false;
    int g_speedIndex = 0;

    float g_botTimer = 0.f;
    bool g_botHolding = false;

    constexpr float kSpeeds[] = { 1.0f, 0.5f, 0.75f, 1.5f, 2.0f };
    constexpr const char* kSpeedLabels[] = {
        "Speed: 1.0x", "Speed: 0.5x", "Speed: 0.75x", "Speed: 1.5x", "Speed: 2.0x"
    };

    void applySpeed() {
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(kSpeeds[g_speedIndex]);
    }

    void updateAutoBotPlayer(PlayerObject* p, float dt) {
        if (!p) return;

        g_botTimer += dt;

        // Ship / Wave: rhythmic hold & release to fly dynamically
        if (p->m_isShip || p->m_isDart) {
            float cycle = p->m_isDart ? 0.22f : 0.35f;
            if (g_botTimer >= cycle) {
                g_botTimer = 0.f;
                g_botHolding = !g_botHolding;
                if (g_botHolding) {
                    p->pushButton(PlayerButton::Jump);
                } else {
                    p->releaseButton(PlayerButton::Jump);
                }
            }
            return;
        }

        // UFO: tap regularly to fly across the level
        if (p->m_isBird) {
            if (g_botTimer >= 0.28f) {
                g_botTimer = 0.f;
                p->pushButton(PlayerButton::Jump);
                p->releaseButton(PlayerButton::Jump);
            }
            return;
        }

        // Ball / Spider / Swing: flip gravity automatically
        if (p->m_isBall || p->m_isSpider || p->m_isSwing) {
            if (g_botTimer >= 0.48f) {
                g_botTimer = 0.f;
                p->pushButton(PlayerButton::Jump);
                p->releaseButton(PlayerButton::Jump);
            }
            return;
        }

        // Cube / Robot: jump automatically when grounded or on a steady rhythm
        if (p->m_isOnGround || g_botTimer >= 0.42f) {
            if (g_botTimer >= 0.25f) {
                g_botTimer = 0.f;
                p->pushButton(PlayerButton::Jump);
                if (!p->m_isRobot) {
                    p->releaseButton(PlayerButton::Jump);
                }
            }
        } else if (p->m_isRobot && g_botTimer >= 0.14f) {
            p->releaseButton(PlayerButton::Jump);
        }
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
        offSpr->setScale(0.72f);
        onSpr->setScale(0.72f);

