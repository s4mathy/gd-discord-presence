// Ventana "Llamada en PC": Discord web (extension) o app de escritorio (receptor)
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/binding/CCMenuItemToggler.hpp>
#include "deafen.hpp"

using namespace geode::prelude;

namespace {
class RemotePopup : public Popup {
    CCLabelBMFont* m_mode = nullptr;
    CCLabelBMFont* m_key = nullptr;
    CCLabelBMFont* m_hint = nullptr;
    CCMenu* m_keyMenu = nullptr;

    CCLabelBMFont* text(std::string const& value, char const* font, float scale, float x, float y) {
        auto label = CCLabelBMFont::create(value.c_str(), font);
        label->setScale(scale);
        label->setPosition({x, y});
        m_mainLayer->addChild(label);
        return label;
    }

    void button(CCMenu* menu, char const* caption, SEL_MenuHandler handler, float x, float y, int tag = 0) {
        auto item = CCMenuItemSpriteExtra::create(
            ButtonSprite::create(caption, "bigFont.fnt", "GJ_button_04.png", .8f), this, handler);
        item->setScale(.6f);
        item->setTag(tag);
        item->setPosition({x, y});
        menu->addChild(item);
    }

    void refresh() {
        bool app = deafen::appMode();
        m_mode->setString(app ? "Discord: App de PC" : "Discord: Web");
        m_key->setString(("Ctrl+Shift+" + deafen::appKey()).c_str());
        m_key->setVisible(app);
        m_keyMenu->setVisible(app);
        m_hint->setString(app ? "Pon esta tecla en Discord y abre el receptor en la PC"
                              : "Usa la extension de Chrome en la PC");
        m_hint->limitLabelWidth(310.f, .65f, .1f);
    }

    void onToggle(CCObject* sender) {
        deafen::setRemote(!static_cast<CCMenuItemToggler*>(sender)->isToggled());
    }

    void onMode(CCObject*) {
        deafen::setAppMode(!deafen::appMode());
        refresh();
    }

    void onKey(CCObject* sender) {
        deafen::stepAppKey(static_cast<CCNode*>(sender)->getTag());
        refresh();
    }

    bool init() {
        if (!Popup::init(340.f, 270.f)) return false;
        this->setTitle("Llamada en PC");

        auto toggle = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(RemotePopup::onToggle), .7f);
        toggle->toggle(deafen::remote());
        toggle->setPosition({40.f, 215.f});
        m_buttonMenu->addChild(toggle);
        this->text("Mi llamada esta en la PC", "bigFont.fnt", .4f, 175.f, 215.f);
        this->text("Codigo para la PC. No lo compartas:", "chatFont.fnt", .65f, 170.f, 185.f);
        this->text(deafen::code(), "bigFont.fnt", .55f, 170.f, 162.f);

        m_mode = this->text("", "bigFont.fnt", .4f, 130.f, 126.f);
        this->button(m_buttonMenu, "Cambiar", menu_selector(RemotePopup::onMode), 280.f, 126.f);

        m_key = this->text("", "goldFont.fnt", .7f, 170.f, 86.f);
        m_keyMenu = CCMenu::create();
        m_keyMenu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(m_keyMenu);
        this->button(m_keyMenu, "<", menu_selector(RemotePopup::onKey), 55.f, 86.f, -1);
        this->button(m_keyMenu, ">", menu_selector(RemotePopup::onKey), 285.f, 86.f, 1);

        m_hint = this->text("", "chatFont.fnt", .65f, 170.f, 52.f);
        this->text("La senal viaja por ntfy.sh", "chatFont.fnt", .55f, 170.f, 24.f);
        refresh();
        return true;
    }

public:
    static RemotePopup* create() {
        auto popup = new RemotePopup();
        if (popup->init()) {
            popup->autorelease();
            return popup;
        }
        delete popup;
        return nullptr;
    }
};
}

void deafen::openRemotePopup() {
    RemotePopup::create()->show();
}
