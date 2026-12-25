#define GEODE_DEFINE_EVENT_EXPORTS
#include <fleym.nongd/api.hpp>

#include <optional>
#include <vector>

#include "jukebox/ui/nong_dropdown_layer.hpp"

using namespace geode::prelude;

geode::Result<> jukebox_api::openSongManager(int songID, int levelID) {
    auto* popup = jukebox::NongDropdownLayer::create(
        std::vector<int>{songID}, nullptr, songID, std::optional<int>{levelID}
    );
    if (!popup) return Err("Jukebox could not create the song manager popup");
    popup->show();
    return Ok();
}
