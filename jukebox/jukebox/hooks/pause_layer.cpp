#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PauseLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h>

#include <optional>
#include <vector>

#include "jukebox/ui/nong_dropdown_layer.hpp"

using namespace geode::prelude;

class $modify(JukeboxPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        // The button is added after the vanilla pause menu is built so it stays
        // visible above the pause screen's existing controls.
        auto* disc = CCSprite::createWithSpriteFrameName("JB_PinDisc.png"_spr);
        if (!disc) {
            log::warn("Jukebox pause button sprite could not be loaded");
            return;
        }

        disc->setScale(0.72f);

        auto* button = CCMenuItemSpriteExtra::create(
            disc,
            this,
            menu_selector(JukeboxPauseLayer::onOpenJukebox)
        );
        if (!button) return;
        button->setID("jukebox-pause-button"_spr);

        auto* menu = CCMenu::create();
        if (!menu) return;
        menu->setID("jukebox-pause-menu"_spr);
        menu->addChild(button);
        menu->setPosition({CCDirector::sharedDirector()->getWinSize().width - 38.f,
                           CCDirector::sharedDirector()->getWinSize().height * 0.5f});
        this->addChild(menu, 1000);
    }

    void onOpenJukebox(CCObject*) {
        auto* gameManager = GameManager::get();
        auto* playLayer = gameManager ? gameManager->m_playLayer : nullptr;
        auto* level = playLayer ? playLayer->m_level : nullptr;
        if (!level) {
            geode::Notification::create("No active level found", NotificationIcon::Warning)->show();
            return;
        }

        // Jukebox stores RobTop music under negative IDs (-1 for track 0,
        // -2 for track 1, etc.). Custom songs keep their normal positive ID.
        const int songID = level->m_songID > 0
            ? level->m_songID
            : -(level->m_audioTrack + 1);

        std::vector<int> songIDs{songID};
        std::optional<int> levelID = level->m_levelID;

        // NongDropdownLayer does not dereference its parent widget; passing
        // nullptr lets the same existing Jukebox song manager be reused here.
        auto* popup = jukebox::NongDropdownLayer::create(
            std::move(songIDs),
            nullptr,
            songID,
            levelID
        );
        if (!popup) {
            geode::Notification::create("Could not open Jukebox", NotificationIcon::Error)->show();
            return;
        }

        popup->setZOrder(106);
        popup->show();
    }
};
