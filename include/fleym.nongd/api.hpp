#pragma once

#include <Geode/loader/EventExport.hpp>

#undef MY_MOD_ID
#define MY_MOD_ID "fleym.nongd"

namespace jukebox_api {
    GEODE_EVENT_EXPORT(geode::Result<>, openSongManager, (int songID, int levelID), (songID, levelID));
}
