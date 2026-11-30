// Detector de speedhack, independiente del menu de hacks que se use.
// Compara tres tiempos por fotograma:
//   game: el que recibe el nivel (aqui ya se nota cualquier speedhack)
//   raw:  el que midio el motor antes de que un speedhack lo cambie
//   real: el reloj del sistema
// Mas rapido: game/real alto. Mas lento: ademas game/raw bajo, asi el lag no cuenta.
#pragma once
#include <algorithm>
#include <cmath>

namespace speed {

constexpr double WINDOW = 0.5;    // segundos reales que se promedian
constexpr int NEEDED = 3;         // ventanas seguidas para confirmar
// Se marca desde 1.10x hacia arriba y desde 0.90x hacia abajo (con margen de redondeo)
constexpr double FAST = 1.095;
constexpr double SLOW = 0.905;
// Si solo el reloj nota que va rapido (el motor no), se exige una diferencia mayor
constexpr double FAST_CLOCK_ONLY = 1.15;
constexpr double MAX_GAP = 0.25;  // pausas, cargas y tirones grandes se ignoran

enum class Result { Waiting, Clean, Suspect, Confirmed };

class Detector {
	double m_game = 0, m_raw = 0, m_real = 0;
	int m_streak = 0, m_side = 0;
	double m_low = 0, m_high = 0, m_value = 1;

	void clearWindow() { m_game = m_raw = m_real = 0; }

	// 1 mas rapido, -1 mas lento, 0 normal
	int classify(double& value) const {
		double byClock = m_game / m_real;
		double byEngine = m_raw > 0 ? m_game / m_raw : 1;
		bool engine = byEngine > FAST || byEngine < SLOW;
		value = engine ? byEngine : byClock;
		if ((byClock > FAST && byEngine > FAST) || byClock > FAST_CLOCK_ONLY) return 1;
		if (byClock < SLOW && byEngine < SLOW) return -1;
		return 0;
	}

public:
	void reset() { clearWindow(); m_streak = m_side = 0; m_value = 1; }

	// Velocidad confirmada, con dos decimales
	double value() const { return std::round(m_value * 100) / 100; }

	bool suspicious() const { return m_streak > 0; }

	Result frame(double game, double raw, double real) {
		if (real <= 0 || real > MAX_GAP) {
			clearWindow();
			return Result::Waiting;
		}
		m_game += game;
		m_raw += raw;
		m_real += real;
		if (m_real < WINDOW) return Result::Waiting;

		double value = 1;
		int side = classify(value);
		clearWindow();
		if (side == 0) {
			m_streak = m_side = 0;
			return Result::Clean;
		}
		// Las ventanas deben coincidir: un valor que salta es lag, no speedhack
		if (side != m_side || std::max(m_high, value) > std::min(m_low, value) * 1.15) {
			m_side = side;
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
		bool clean = m_streak == 0;
		if (clean && m_real >= 0.2) {
			double value = 1;
			clean = classify(value) == 0;
		}
		clearWindow();
		return clean;
	}
};

}
