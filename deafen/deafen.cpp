// Auto deafen. Android: lo ejecuta la app auxiliar. Windows: atajo global de Discord
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include "deafen.hpp"
#ifdef GEODE_IS_ANDROID
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#else
#include <chrono>
#include <thread>
#endif

#include <chrono>

using namespace geode::prelude;

static bool g_deafened = false;

#ifdef GEODE_IS_ANDROID
// Habla por UDP local con la app GD Discord RPC
static int g_sock = -1;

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

#else
// Ctrl+Shift+F9 debe estar puesto en Discord como "Activar/desactivar ensordecer".
// Es un interruptor: el mismo atajo ensordece y devuelve el audio.
static void pressKeys(bool down) {
    WORD const keys[] = {VK_CONTROL, VK_SHIFT, VK_F9};
    INPUT input[3] = {};
    for (int i = 0; i < 3; i++) {
        WORD key = keys[down ? i : 2 - i];
        input[i].type = INPUT_KEYBOARD;
        input[i].ki.wVk = key;
        input[i].ki.wScan = static_cast<WORD>(MapVirtualKeyW(key, MAPVK_VK_TO_VSC));
        input[i].ki.dwFlags = down ? 0 : KEYEVENTF_KEYUP;
    }
    SendInput(3, input, sizeof(INPUT));
}

static void send(const char*) {
    pressKeys(true);
    // Discord puede no ver una pulsacion instantanea
    std::thread([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(60));
        pressKeys(false);
    }).detach();
}
#endif

// Llamada en otra PC (Discord web): se avisa a la extension por ntfy.sh
static void sendRemote(const char* cmd) {
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    web::WebRequest request;
    request.header("Cache", "no");
    request.bodyString(fmt::format("{}:{}", cmd, now));
    async::spawn(
        request.post("https://ntfy.sh/gdad-" + deafen::code()),
        [](web::WebResponse response) {
            if (!response.ok()) Notification::create("Auto deafen: no se pudo avisar a la PC", NotificationIcon::Error)->show();
        }
    );
}

static bool g_remote = false; // por donde se mando el ultimo ensordecer

static void setDeafened(bool value) {
    if (g_deafened == value) return;
    g_deafened = value;
    if (value) g_remote = deafen::remote();
    auto cmd = value ? "deafen" : "undeafen";
    if (g_remote) sendRemote(cmd);
    else send(cmd);
}

class $modify(DeafenPlayLayer, PlayLayer) {
    struct Fields {
        bool tried = false;   // una sola orden por intento
        int waiting = 0;      // frames esperando respuesta de la app
    };

#if GEODE_COMP_GD_VERSION >= 22091
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
#else
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
#endif
        this->schedule(schedule_selector(DeafenPlayLayer::watch));
        return true;
    }

    void watch(float) {
        auto fields = m_fields.self();
#ifdef GEODE_IS_ANDROID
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
#endif

        if (!m_player1 || m_player1->m_isDead) {
            setDeafened(false);
            return;
        }
        // Solo intentos desde 0%: ni practica, ni StartPos, ni plataforma
        if (fields->tried || m_isPracticeMode || m_isTestMode || m_level->isPlatformer()) return;
        if (m_hasCompletedLevel || !deafen::enabled()) return;
        if (this->getCurrentPercentInt() < deafen::percent()) return;
        fields->tried = true;
#ifdef GEODE_IS_ANDROID
        fields->waiting = deafen::remote() ? 0 : 90;
#endif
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
