#pragma once
#include <Geode/Geode.hpp>
#include <random>
#include <string>
#include <functional>
#include <cmath>

class Slider;
namespace geode { class TextInput; }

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
	// Ajuste por nivel: un solo numero guardado. 0 = sin ajuste propio, +N = activo al N%, -N = apagado (recuerda N%)
	inline std::string levelKey(GJGameLevel* level) {
		int id = level->m_levelID.value();
		return id > 0 ? std::to_string(id) : "local-" + std::string(level->m_levelName);
	}
	inline int64_t ownRaw(GJGameLevel* level) {
		return geode::Mod::get()->getSavedValue<int64_t>("deafen-lv-" + levelKey(level), 0);
	}
	inline bool hasOwn(GJGameLevel* level) { return ownRaw(level) != 0; }
	inline void clearOwn(GJGameLevel* level) { geode::Mod::get()->setSavedValue<int64_t>("deafen-lv-" + levelKey(level), 0); }
	inline void setOwn(GJGameLevel* level, bool on, int percent) {
		int64_t value = std::clamp(percent, 1, 99);
		geode::Mod::get()->setSavedValue<int64_t>("deafen-lv-" + levelKey(level), on ? value : -value);
	}
	struct Config { bool enabled; int percent; };
	inline Config forLevel(GJGameLevel* level) {
		int64_t raw = level ? ownRaw(level) : 0;
		if (raw == 0) return {enabled(), percent()};
		return {raw > 0, static_cast<int>(raw < 0 ? -raw : raw)};
	}

	// Barra como la de volumen + campo para escribir el % exacto
	class PercentControl : public cocos2d::CCNode {
		Slider* m_slider = nullptr;
		geode::TextInput* m_input = nullptr;
		int m_percent = 50;
		std::function<void(int)> m_onChange;

		bool init(float width, int initial, int touchPriority, std::function<void(int)> onChange);
		void apply(int value, bool fromText, bool fromSlider);
		void onSlider(cocos2d::CCObject* sender);
	public:
		static PercentControl* create(float width, int initial, int touchPriority, std::function<void(int)> onChange);
		void setPercent(int value);
	};
	void openLevelPopup();

	inline void setPercent(int value) {
		geode::Mod::get()->setSavedValue<int64_t>("deafen-percent", std::clamp(value, 1, 99));
	}
}
