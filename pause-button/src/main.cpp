#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PauseLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h>

#include <fleym.nongd/api.hpp>

using namespace geode::prelude;

class $modify(JukeboxPauseButtonLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto* disc = CCSprite::createWithSpriteFrameName("JB_PinDisc.png"_spr);
        if (!disc) {
            log::warn("Jukebox pause button: Jukebox sprite is unavailable");
            return;
        }
        disc->setScale(0.72f);

        auto* button = CCMenuItemSpriteExtra::create(
            disc, this, menu_selector(JukeboxPauseButtonLayer::onOpenJukebox)
        );
        if (!button) return;
        button->setID("jukebox-pause-button"_spr);

        auto* menu = CCMenu::create();
        if (!menu) return;
        menu->setID("jukebox-pause-menu"_spr);
        menu->addChild(button);
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width - 38.f, winSize.height * 0.5f});
        this->addChild(menu, 1000);
    }

    void onOpenJukebox(CCObject*) {
        auto* gm = GameManager::get();
        auto* playLayer = gm ? gm->m_playLayer : nullptr;
        auto* level = playLayer ? playLayer->m_level : nullptr;
        if (!level) return;

        const int songID = level->m_songID > 0
            ? level->m_songID
            : -(level->m_audioTrack + 1);

        auto result = jukebox_api::openSongManager(songID, level->m_levelID);
        if (result.isErr()) {
            FLAlertLayer::create("Jukebox", result.unwrapErr().c_str(), "OK")->show();
        }
    }
};
