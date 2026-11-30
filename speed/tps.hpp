// Detector de TPS / physics bypass, independiente del menu de hacks.
// El juego normal hace 240 pasos de fisica por segundo de juego
// (con Time Warp menor que 1, mas pasos en proporcion). Se cuentan los pasos
// reales y se comparan con el tiempo de juego, asi el speedhack y el lag no afectan.
#pragma once
#include <algorithm>
#include <cmath>

namespace tps {

constexpr double WINDOW = 0.5;   // segundos de juego que se promedian
constexpr int NEEDED = 3;        // ventanas seguidas para confirmar
constexpr double LIMIT = 244;    // por encima de 240, con margen de redondeo

enum class Result { Waiting, Clean, Suspect, Confirmed };

class Detector {
	double m_steps = 0, m_time = 0;
	int m_streak = 0;
	double m_low = 0, m_high = 0, m_value = 240;

	void clearWindow() { m_steps = m_time = 0; }

public:
	void reset() { clearWindow(); m_streak = 0; m_value = 240; }
	int value() const { return static_cast<int>(std::lround(m_value)); }
	bool suspicious() const { return m_streak > 0; }

	// Una llamada por actualizacion del nivel: pasos hechos, tiempo que avanzaron y Time Warp
	Result frame(int steps, double delta, double timewarp) {
		// Los fotogramas sin avance (FPS altos, reanudar) no cuentan
		if (steps <= 0 || delta <= 0 || timewarp <= 0) return Result::Waiting;
		if (delta > 0.25) {
			clearWindow();
			return Result::Waiting;
		}
		m_steps += steps * std::min(1.0, timewarp);
		m_time += delta;
		if (m_time < WINDOW) return Result::Waiting;

		double value = m_steps / m_time;
		clearWindow();
		if (value <= LIMIT) {
			m_streak = 0;
			return Result::Clean;
		}
		if (m_streak == 0 || std::max(m_high, value) > std::min(m_low, value) * 1.15) {
			m_streak = 0;
			m_low = m_high = value;
		}
		m_low = std::min(m_low, value);
		m_high = std::max(m_high, value);
		if (++m_streak < NEEDED) return Result::Suspect;
		m_streak = NEEDED;
		m_value = value;
		m_low = m_high = value;
		return Result::Confirmed;
	}

	// Cierra el intento. Devuelve true si el progreso pendiente es limpio
	bool finish() {
		bool clean = m_streak == 0 && !(m_time >= 0.2 && m_steps / m_time > LIMIT);
		clearWindow();
		return clean;
	}
};

}
