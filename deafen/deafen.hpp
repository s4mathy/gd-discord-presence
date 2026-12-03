#pragma once
#include <Geode/Geode.hpp>

// Opciones guardadas del auto deafen (se cambian en el menu de pausa)
namespace deafen {
	inline bool enabled() { return geode::Mod::get()->getSavedValue<bool>("deafen-enabled", false); }
	inline int percent() { return static_cast<int>(geode::Mod::get()->getSavedValue<int64_t>("deafen-percent", 50)); }
	inline void setEnabled(bool value) { geode::Mod::get()->setSavedValue("deafen-enabled", value); }
	inline void setPercent(int value) {
		geode::Mod::get()->setSavedValue<int64_t>("deafen-percent", std::clamp(value, 1, 99));
	}
}
