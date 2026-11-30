// g++ -std=c++17 speed/test.cpp -o /tmp/speedtest && /tmp/speedtest
#include "speed.hpp"
#include <cstdio>
#include <functional>
#include <random>

using speed::Detector;
using speed::Result;

struct Frame { double game, raw, real; };

static int fails = 0;

static void run(const char* name, bool expected, double expectedValue, std::function<Frame(int, std::mt19937&)> make) {
	int detected = 0;
	double value = 1, when = -1;
	for (int seed = 0; seed < 200; seed++) {
		std::mt19937 rng(seed);
		Detector d;
		double t = 0;
		for (int i = 0; t < 60; i++) {
			Frame f = make(i, rng);
			t += f.real;
			if (d.frame(f.game, f.raw, f.real) == Result::Confirmed) {
				detected++;
				value = d.value();
				if (seed == 0) when = t;
				break;
			}
		}
	}
	bool ok = expected ? detected == 200 && std::abs(value - expectedValue) < 0.005 : detected == 0;
	if (!ok) fails++;
	std::printf("%s %-44s detectado %3d/200", ok ? "OK   " : "FALLA", name, detected);
	if (detected) std::printf("  x%g a los %.1f s", value, when);
	std::printf("\n");
}

static double uni(std::mt19937& r, double a, double b) { return std::uniform_real_distribution<double>(a, b)(r); }

int main() {
	const double f60 = 1.0 / 60;
	// Sin speedhack: nunca debe detectar
	run("60 FPS estables", false, 1, [=](int, auto&) { return Frame{f60, f60, f60}; });
	run("240 FPS estables", false, 1, [](int, auto&) { return Frame{1.0 / 240, 1.0 / 240, 1.0 / 240}; });
	run("FPS muy irregulares (10-120)", false, 1, [](int, auto& r) { double x = uni(r, 1.0 / 120, 0.1); return Frame{x, x, x}; });
	run("reloj con ruido +-30%", false, 1, [=](int, auto& r) { double x = f60 * uni(r, 0.7, 1.3); return Frame{x, x, f60 * uni(r, 0.7, 1.3)}; });
	run("tirones frecuentes y pausas", false, 1, [=](int i, auto&) { double x = i % 47 == 0 ? 0.2 : i % 301 == 0 ? 3.0 : f60; return Frame{x, x, x}; });
	run("motor con tiempo fijo y lag a 30 FPS", false, 1, [=](int, auto&) { return Frame{f60, f60, 1.0 / 30}; });
	run("motor va un fotograma atrasado", false, 1, [=](int i, auto&) { double now = i % 2 ? 0.05 : f60, before = i % 2 ? f60 : 0.05; return Frame{before, before, now}; });
	for (double s : {0.85, 0.88, 0.9, 0.95, 1.05, 1.1, 1.12, 1.15}) {
		char name[64];
		std::snprintf(name, sizeof name, "cambio pequeno x%g", s);
		run(name, false, 1, [=](int, auto& r) { double x = uni(r, 1.0 / 120, 0.05); return Frame{x * s, x, x}; });
	}
	// Con speedhack: siempre debe detectar
	for (double s : {0.1, 0.25, 0.5, 0.73, 0.8, 0.84, 1.16, 1.25, 1.28, 1.5, 2.0, 2.67, 5.0}) {
		char name[64];
		std::snprintf(name, sizeof name, "speedhack x%g a 60 FPS", s);
		run(name, true, s, [=](int, auto&) { return Frame{f60 * s, f60, f60}; });
		std::snprintf(name, sizeof name, "speedhack x%g con FPS irregulares", s);
		run(name, true, s, [=](int, auto& r) { double x = uni(r, 1.0 / 120, 0.05); return Frame{x * s, x, x}; });
	}
	run("speedhack x2 que altera tambien el motor", true, 2, [=](int, auto&) { return Frame{f60 * 2, f60 * 2, f60}; });

	// Progreso pendiente al terminar el intento
	Detector d;
	for (int i = 0; i < 20; i++) d.frame(f60, f60, f60);
	bool a = d.finish();
	for (int i = 0; i < 20; i++) d.frame(f60 / 2, f60, f60);
	bool b = d.finish();
	if (!a || b) fails++;
	std::printf("%s intento corto: normal cuenta, con speedhack no\n", a && !b ? "OK   " : "FALLA");

	std::printf("%s\n", fails ? "HAY FALLOS" : "TODO OK");
	return fails != 0;
}
