// g++ -std=c++17 speed/test_tps.cpp -o /tmp/tpstest && /tmp/tpstest
#include "tps.hpp"
#include <cstdio>
#include <random>

using tps::Detector;
using tps::Result;

static int fails = 0;

// Imita al juego: el tiempo se acumula y se reparte en pasos de 1/rate
static void run(const char* name, double rate, double fps, double timewarp, bool irregular, int expected) {
	int detected = 0, value = 0;
	for (int seed = 0; seed < 100; seed++) {
		std::mt19937 rng(seed);
		Detector d;
		double extra = 0, t = 0;
		while (t < 40) {
			double dt = irregular ? std::uniform_real_distribution<double>(1.0 / 360, 0.06)(rng) : 1.0 / fps;
			t += dt;
			extra += dt;
			double step = std::min(1.0, timewarp) / rate;
			double delta = std::floor(extra / step) * step;
			extra -= delta;
			int steps = static_cast<int>(std::lround(std::max(1.0, delta / step)));
			if (d.frame(steps, delta, timewarp) == Result::Confirmed) {
				detected++;
				value = d.value();
				break;
			}
		}
	}
	bool ok = expected ? detected == 100 && std::abs(value - expected) <= 2 : detected == 0;
	if (!ok) fails++;
	std::printf("%s %-40s detectado %3d/100 %d\n", ok ? "OK   " : "FALLA", name, detected, detected ? value : 0);
}

int main() {
	for (double fps : {30.0, 60.0, 90.0, 120.0, 144.0, 240.0, 360.0, 1000.0}) {
		char name[64];
		std::snprintf(name, sizeof name, "normal 240 TPS a %g FPS", fps);
		run(name, 240, fps, 1, false, 0);
	}
	run("normal con FPS irregulares", 240, 60, 1, true, 0);
	run("normal con Time Warp 0.5", 240, 60, 0.5, false, 0);
	run("normal con Time Warp 2", 240, 60, 2, false, 0);
	run("60 TPS (por debajo no se marca)", 60, 60, 1, false, 0);
	for (int rate : {260, 360, 480, 1000, 2400}) {
		char name[64];
		std::snprintf(name, sizeof name, "bypass %d TPS a 60 FPS", rate);
		run(name, rate, 60, 1, false, rate);
		std::snprintf(name, sizeof name, "bypass %d TPS irregular", rate);
		run(name, rate, 60, 1, true, rate);
	}
	run("bypass 480 con Time Warp 0.5", 480, 60, 0.5, false, 480);

	Detector d;
	for (int i = 0; i < 20; i++) d.frame(4, 4.0 / 240, 1);
	bool a = d.finish();
	for (int i = 0; i < 20; i++) d.frame(8, 4.0 / 240, 1);
	bool b = d.finish();
	if (!a || b) fails++;
	std::printf("%s intento corto: normal cuenta, con bypass no\n", a && !b ? "OK   " : "FALLA");
	std::printf("%s\n", fails ? "HAY FALLOS" : "TODO OK");
	return fails != 0;
}
