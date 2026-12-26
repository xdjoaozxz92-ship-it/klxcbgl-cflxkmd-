#include "Includes.hpp"
#include "GamerPopup.hpp"
#include "PlayLayer.hpp"
#include "Overlay.hpp"

#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/loader/SettingV3.hpp>

$on_mod(Loaded) {

    setHookEnabled("PlayLayer::postUpdate", false);

    listenForSettingChanges<int>("overlay-opacity", [](int value) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                overlay->setOpacity(value);
            }
        }
    });

    listenForSettingChanges<float>("speed", [](float) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                if (pl->m_fields->started) {
                    queueInMainThread([pl = Ref(pl)] {
                        pl->startGuitarHero(false);
                    });
                }
            }
        }
    });

    listenForSettingChanges<std::string>("note-style", [](std::string) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                if (pl->m_fields->started) {
                    queueInMainThread([pl = Ref(pl)] {
                        pl->startGuitarHero(false);
                    });
                }
            }
        }
    });

    listenForSettingChanges<int>("click-threshold", [](int) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                if (pl->m_fields->started) {
                    queueInMainThread([pl = Ref(pl)] {
                        pl->startGuitarHero(false);
                    });
                }
            }
        }
    });

    listenForSettingChanges<bool>("show-accuracy", [](bool) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                if (pl->m_fields->started) {
                    queueInMainThread([overlay = Ref(overlay)] {
                        overlay->LABELS();
                    });
                }
            }
        }
    });

    listenForSettingChanges<bool>("show-combo", [](bool) {
        if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
            if (auto overlay = pl->m_fields->overlay) {
                if (pl->m_fields->started) {
                    queueInMainThread([overlay = Ref(overlay)] {
                        overlay->LABELS();
                    });
                }
            }
        }
    });

    // listenForSettingChanges<bool>("show-combo", [](bool) {
    //     if (auto pl = static_cast<ProPlayLayer*>(PlayLayer::get())) {
    //         if (auto overlay = pl->m_fields->overlay) {
    //             if (pl->m_fields->started) {
    //                 queueInMainThread([pl = Ref(pl), overlay = Ref(overlay)] {
    //                     overlay->LABELS();
    //                 });
    //             }
    //         }
    //     }
    // });

}

class $modify(GeoHeroPauseLayer, PauseLayer) {

    void customSetup() {
        PauseLayer::customSetup();

        auto spr = CCSprite::createWithSpriteFrameName("GJ_plainBtn_001.png");

        auto spr2 = CCSprite::create("icon.png"_spr);
        spr2->setPosition(spr->getContentSize() / 2.f + CCPoint{0.5f, -0.5f});
        spr->addChild(spr2);
        spr->setScale(0.6f);

        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(GeoHeroPauseLayer::onGeoHero));
        btn->setID("geohero-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("geohero-menu"_spr);
        menu->setPosition({30.f, CCDirector::get()->getWinSize().height / 2.f});
        menu->addChild(btn);

        this->addChild(menu, 100);
    }

    void onGeoHero(CCObject*) {
        if (auto pl = PlayLayer::get()) {
            GamerPopup::create(pl->m_level)->show();
        }
    }

};
