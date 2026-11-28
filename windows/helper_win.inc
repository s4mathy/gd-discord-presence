// Windows: habla directo con la app de Discord por su canal local (no necesita app auxiliar).
#include <Geode/ui/Notification.hpp>
#include <windows.h>
#include <cstdint>
#include <ctime>
#include <string>

using namespace geode::prelude;

namespace {
	constexpr auto CLIENT_ID = "356942674672091136"; // aplicacion "Geometry Dash"

	HANDLE g_pipe = INVALID_HANDLE_VALUE;
	std::string g_sent;
	time_t g_sentAt = 0;
	int g_nonce = 0;

	void closePipe() {
		if (g_pipe != INVALID_HANDLE_VALUE) CloseHandle(g_pipe);
		g_pipe = INVALID_HANDLE_VALUE;
		g_sent.clear();
		g_sentAt = 0;
	}

	bool writeFrame(uint32_t opcode, const std::string& body) {
		std::string frame;
		uint32_t header[2] = { opcode, static_cast<uint32_t>(body.size()) };
		frame.append(reinterpret_cast<const char*>(header), sizeof(header));
		frame += body;
		DWORD written = 0;
		return WriteFile(g_pipe, frame.data(), static_cast<DWORD>(frame.size()), &written, nullptr)
			&& written == frame.size();
	}

	// Vaciar las respuestas de Discord para que el canal no se llene
	void drain() {
		DWORD available = 0;
		while (g_pipe != INVALID_HANDLE_VALUE && PeekNamedPipe(g_pipe, nullptr, 0, nullptr, &available, nullptr) && available > 0) {
			char buffer[1024];
			DWORD read = 0;
			DWORD want = available < sizeof(buffer) ? available : static_cast<DWORD>(sizeof(buffer));
			if (!ReadFile(g_pipe, buffer, want, &read, nullptr) || read == 0) break;
			log::debug("Discord: {}", std::string(buffer, read));
		}
	}

	bool connectPipe() {
		if (g_pipe != INVALID_HANDLE_VALUE) return true;
		for (int i = 0; i < 10; i++) {
			auto path = fmt::format("\\\\.\\pipe\\discord-ipc-{}", i);
			g_pipe = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
			if (g_pipe == INVALID_HANDLE_VALUE) continue;
			if (writeFrame(0, fmt::format(R"({{"v":1,"client_id":"{}"}})", CLIENT_ID))) return true;
			closePipe();
		}
		return false;
	}
}

bool apphelper::probe() {
	return connectPipe();
}

void apphelper::promptInstall() {
	Notification::create("En PC no necesitas app auxiliar", NotificationIcon::Info)->show();
}

void apphelper::send(const std::string& json) {
	if (!connectPipe()) return;
	drain();

	// Discord limita los cambios: como mucho uno cada 4 s; repetir igual cada 15 s
	auto now = time(nullptr);
	if (now - g_sentAt < 4) return;
	if (json == g_sent && now - g_sentAt < 15) return;

	auto parsed = matjson::parse(json);
	if (!parsed) return;
	auto in = parsed.unwrap();
	auto text = [&](const char* key) { return in[key].asString().unwrapOr(""); };

	auto activity = matjson::makeObject({
		{"details", text("details")},
		{"state", text("state")},
		{"timestamps", matjson::makeObject({{"start", in["start"].asInt().unwrapOr(0)}})},
	});
	if (!text("smallKey").empty()) {
		activity["assets"] = matjson::makeObject({
			{"small_image", text("smallKey")},
			{"small_text", text("smallText")},
		});
	}

	auto message = matjson::makeObject({
		{"cmd", "SET_ACTIVITY"},
		{"args", matjson::makeObject({
			{"pid", static_cast<int>(GetCurrentProcessId())},
			{"activity", activity},
		})},
		{"nonce", std::to_string(++g_nonce)},
	});

	if (!writeFrame(1, message.dump(matjson::NO_INDENTATION))) {
		closePipe();
		return;
	}
	g_sent = json;
	g_sentAt = now;
}

void apphelper::stop() {
	closePipe();
}
