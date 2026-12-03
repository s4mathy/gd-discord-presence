#pragma once
#include <Geode/Geode.hpp>
#include <random>
#include <string>
#include <vector>
#include <algorithm>

// Opciones guardadas del auto deafen (se cambian en el menu de pausa)
namespace deafen {
	inline bool enabled() { return geode::Mod::get()->getSavedValue<bool>("deafen-enabled", false); }
	inline int percent() { return static_cast<int>(geode::Mod::get()->getSavedValue<int64_t>("deafen-percent", 50)); }
	inline void setEnabled(bool value) { geode::Mod::get()->setSavedValue("deafen-enabled", value); }
	inline bool remote() { return geode::Mod::get()->getSavedValue<bool>("deafen-remote", false); }
	inline void setRemote(bool value) { geode::Mod::get()->setSavedValue("deafen-remote", value); }
	// Codigo privado que une este juego con la extension del navegador
	inline std::string code() {
		auto value = geode::Mod::get()->getSavedValue<std::string>("deafen-code", "");
		if (value.size() == 16) return value;
		static char const letters[] = "abcdefghjkmnpqrstuvwxyz23456789";
		std::random_device random;
		std::uniform_int_distribution<int> pick(0, sizeof(letters) - 2);
		value.clear();
		for (int i = 0; i < 16; i++) value += letters[pick(random)];
		geode::Mod::get()->setSavedValue("deafen-code", value);
		return value;
	}
#ifdef GEODE_IS_WINDOWS
	// Tecla que se pulsa; mods: 1 Ctrl, 2 Shift, 4 Alt. Por defecto Ctrl+Shift+F9
	inline int key() { return static_cast<int>(geode::Mod::get()->getSavedValue<int64_t>("deafen-key", VK_F9)); }
	inline int mods() { return static_cast<int>(geode::Mod::get()->getSavedValue<int64_t>("deafen-mods", 3)); }
	inline void setKey(int key, int mods) {
		geode::Mod::get()->setSavedValue<int64_t>("deafen-key", key);
		geode::Mod::get()->setSavedValue<int64_t>("deafen-mods", mods);
	}
	// Flechas, Inicio, Fin, Insert, Supr, etc.
	inline bool isExtended(int vk) { return (vk >= VK_PRIOR && vk <= VK_DELETE) || vk == VK_DIVIDE || vk == VK_NUMLOCK; }
	std::string keyName();
	void openKeyPopup();
#endif
	// Llamada en la app de escritorio de otra PC: Ctrl+Shift+<tecla>
	inline bool appMode() { return geode::Mod::get()->getSavedValue<bool>("deafen-app", false); }
	inline void setAppMode(bool value) { geode::Mod::get()->setSavedValue("deafen-app", value); }
	inline std::string appKey() { return geode::Mod::get()->getSavedValue<std::string>("deafen-app-key", "D"); }
	inline void stepAppKey(int step) {
		std::vector<std::string> keys;
		for (char c = 'A'; c <= 'Z'; c++) keys.emplace_back(1, c);
		for (char c = '0'; c <= '9'; c++) keys.emplace_back(1, c);
		for (int i = 1; i <= 12; i++) keys.push_back("F" + std::to_string(i));
		int size = static_cast<int>(keys.size());
		int index = static_cast<int>(std::find(keys.begin(), keys.end(), appKey()) - keys.begin()) % size;
		geode::Mod::get()->setSavedValue("deafen-app-key", keys[(index + step + size) % size]);
	}
	void openRemotePopup();
	inline void setPercent(int value) {
		geode::Mod::get()->setSavedValue<int64_t>("deafen-percent", std::clamp(value, 1, 99));
	}
}
