// Windows: elegir la tecla que el mod pulsa para ensordecer
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include "deafen.hpp"
#ifdef GEODE_IS_WINDOWS

using namespace geode::prelude;

static std::string singleKey(int vk) {
    UINT scan = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    LONG param = static_cast<LONG>(scan << 16);
    if (deafen::isExtended(vk)) param |= 1 << 24;
    char name[64] = {};
    if (GetKeyNameTextA(param, name, sizeof(name)) > 0) {
        // La fuente del juego solo dibuja ASCII
        std::string text = name;
        if (std::all_of(text.begin(), text.end(), [](unsigned char c) { return c >= 32 && c < 127; })) return text;
    }
    return fmt::format("Tecla {}", vk);
}

std::string deafen::keyName() {
    std::string text;
    if (mods() & 1) text += "Ctrl+";
    if (mods() & 2) text += "Shift+";
    if (mods() & 4) text += "Alt+";
    return text + singleKey(key());
}

namespace {
class KeyPopup : public Popup {
    CCLabelBMFont* m_current = nullptr;
    bool m_listening = false;
    bool m_held[256] = {};

    static bool down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

    void show_(std::string const& text) {
        m_current->setString(text.c_str());
        m_current->limitLabelWidth(310.f, .6f, .1f);
    }

    void onChange(CCObject*) {
        for (int vk = 0; vk < 256; vk++) m_held[vk] = down(vk);
        m_listening = true;
        show_("Pulsa la nueva tecla (Esc cancela)");
    }

    void onDefault(CCObject*) {
        m_listening = false;
        deafen::setKey('D', 1 | 2);
        show_(deafen::keyName());
    }

    void poll(float) {
        if (!m_listening) return;
        // Desde 0x08 para ignorar los botones del raton
        for (int vk = 0x08; vk < 0xFF; vk++) {
            // Ctrl, Shift, Alt y Windows solos no cuentan
            if ((vk >= VK_SHIFT && vk <= VK_MENU) || (vk >= VK_LSHIFT && vk <= VK_RMENU) || vk == VK_LWIN || vk == VK_RWIN) continue;
            bool now = down(vk);
            bool fresh = now && !m_held[vk];
            m_held[vk] = now;
            if (!fresh) continue;
            if (vk != VK_ESCAPE) {
                int mods = (down(VK_CONTROL) ? 1 : 0) | (down(VK_SHIFT) ? 2 : 0) | (down(VK_MENU) ? 4 : 0);
                deafen::setKey(vk, mods);
            }
            m_listening = false;
            show_(deafen::keyName());
            return;
        }
    }

    void button(char const* text, SEL_MenuHandler handler, float x) {
        auto item = CCMenuItemSpriteExtra::create(
            ButtonSprite::create(text, "goldFont.fnt", "GJ_button_01.png", .8f), this, handler);
        item->setScale(.8f);
        item->setPosition({x, 75.f});
        m_buttonMenu->addChild(item);
    }

    bool init() {
        if (!Popup::init(340.f, 200.f)) return false;
        this->setTitle("Tecla para ensordecer");
        m_current = CCLabelBMFont::create("", "bigFont.fnt");
        m_current->setPosition({170.f, 130.f});
        m_mainLayer->addChild(m_current);
        show_(deafen::keyName());
        this->button("Cambiar tecla", menu_selector(KeyPopup::onChange), 90.f);
        this->button("Default de Discord", menu_selector(KeyPopup::onDefault), 250.f);
        auto hint = CCLabelBMFont::create("Pon la misma tecla en Discord > Atajos de teclado", "chatFont.fnt");
        hint->limitLabelWidth(310.f, .7f, .1f);
        hint->setPosition({170.f, 30.f});
        m_mainLayer->addChild(hint);
        this->schedule(schedule_selector(KeyPopup::poll));
        return true;
    }

public:
    static KeyPopup* create() {
        auto popup = new KeyPopup();
        if (popup->init()) {
            popup->autorelease();
            return popup;
        }
        delete popup;
        return nullptr;
    }
};
}

void deafen::openKeyPopup() {
    KeyPopup::create()->show();
}
#endif
