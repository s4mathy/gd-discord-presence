#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/Notification.hpp>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace geode::prelude;

// Habla por UDP local con la app GD Discord RPC
static int g_sock = -1;
static bool g_deafened = false;

static void send(const char* cmd) {
    if (g_sock < 0) {
        g_sock = ::socket(AF_INET, SOCK_DGRAM, 0);
        if (g_sock < 0) return;
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(47654);
        inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
        ::connect(g_sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    }
    ::send(g_sock, cmd, strlen(cmd), MSG_NOSIGNAL);
}

static void setDeafened(bool value) {
    if (g_deafened == value) return;
    g_deafened = value;
    send(value ? "deafen" : "undeafen");
}

class $modify(DeafenPlayLayer, PlayLayer) {
    struct Fields {
        bool tried = false;   // una sola orden por intento
        int waiting = 0;      // frames esperando respuesta de la app
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        this->schedule(schedule_selector(DeafenPlayLayer::watch));
        return true;
    }

    void watch(float) {
        auto fields = m_fields.self();
        if (fields->waiting > 0) {
            char buf[256];
            auto n = ::recv(g_sock, buf, sizeof(buf) - 1, MSG_DONTWAIT);
            if (n > 0) {
                fields->waiting = 0;
                std::string msg(buf, n);
                if (msg.starts_with("error ")) {
                    Notification::create(msg.substr(6), NotificationIcon::Error)->show();
                }
            } else if (--fields->waiting == 0) {
                Notification::create("Auto deafen: la app no responde", NotificationIcon::Error)->show();
            }
        }

        if (!m_player1 || m_player1->m_isDead) {
            setDeafened(false);
            return;
        }
        // Solo intentos desde 0%: ni practica, ni StartPos, ni plataforma
        if (fields->tried || m_isPracticeMode || m_isTestMode || m_level->isPlatformer()) return;
        if (m_hasCompletedLevel || !Mod::get()->getSettingValue<bool>("enabled")) return;
        if (this->getCurrentPercentInt() < Mod::get()->getSettingValue<int64_t>("percent")) return;
        fields->tried = true;
        fields->waiting = 90;
        setDeafened(true);
    }

    void resetLevel() {
        setDeafened(false);
        PlayLayer::resetLevel();
        m_fields->tried = false;
    }

    void levelComplete() {
        setDeafened(false);
        PlayLayer::levelComplete();
    }

    void onQuit() {
        setDeafened(false);
        PlayLayer::onQuit();
    }
};

class $modify(DeafenPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto menu = this->getChildByID("right-button-menu");
        if (!menu) return;
        auto sprite = CircleButtonSprite::create(CCLabelBMFont::create("AD", "bigFont.fnt"));
        sprite->setScale(.6f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(DeafenPauseLayer::onDeafen));
        button->setID("settings"_spr);
        menu->addChild(button);
        menu->updateLayout();
    }

    void onDeafen(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
