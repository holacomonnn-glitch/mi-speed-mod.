#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
using namespace geode::prelude;

// Velocidades que se pueden elegir en el menú de pausa
static const float SPEEDS[] = {0.5f, 1.0f, 1.5f, 2.0f};
static int g_speedIndex = 1; // empieza en 1.0x

static void applySpeed() {
    float speed = SPEEDS[g_speedIndex];
    CCDirector::sharedDirector()->getScheduler()->setTimeScale(speed);
    log::info("Velocidad: {}x", speed);
}

class $modify(SpeedPause, PauseLayer) {
    struct Fields {
        CCLabelBMFont* m_label = nullptr;
    };

    void customSetup() {
        PauseLayer::customSetup();

        auto menu = CCMenu::create();
        auto sprite = ButtonSprite::create("Velocidad");
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(SpeedPause::onSpeedButton)
        );
        menu->addChild(button);
        menu->setPosition(ccp(60, 60));
        this->addChild(menu);

        m_fields->m_label = CCLabelBMFont::create("1.0x", "bigFont.fnt");
        m_fields->m_label->setScale(0.4f);
        m_fields->m_label->setPosition(ccp(60, 40));
        this->addChild(m_fields->m_label);
    }

    void onSpeedButton(CCObject*) {
        g_speedIndex = (g_speedIndex + 1) % 4;
        applySpeed();
        if (m_fields->m_label) {
            m_fields->m_label->setString(
                fmt::format("{:.1f}x", SPEEDS[g_speedIndex]).c_str()
            );
        }
    }
};
