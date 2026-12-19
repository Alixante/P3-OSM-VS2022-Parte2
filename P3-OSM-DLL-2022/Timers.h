#pragma once
#include "Log.h"
// Timers.h - Cronometres senzills per mesurar cada pas.
// Inclou Log.h per ell mateix (no cal definir LOG enlloc mes).
//
// Us:
//   TIMERS_RESET();              // al principi (esborra estadistiques)
//   { TIMER("insertCami"); insertCami(*it); }   // mesura el bloc
//   TIMERS_REPORT();             // al final: imprimeix la taula
//
// A Caronte (Linux) tot queda buit: no fa res i no afegeix cost.

#if defined(_MSC_VER)

#include <chrono>
#include <map>
#include <string>
#include <sstream>
#include <iomanip>

struct TimerStat
{
	long long ns = 0;      // temps total acumulat
	long long calls = 0;   // nombre de vegades
	long long maxNs = 0;   // la crida mes lenta
};

inline std::map<std::string, TimerStat>& timerStats()
{
	static std::map<std::string, TimerStat> stats;
	return stats;
}

// Mesura des que es crea fins que surt de l'ambit ({ ... })
struct ScopedTimer
{
	std::string name;
	std::chrono::steady_clock::time_point t0;

	ScopedTimer(const char* n) : name(n), t0(std::chrono::steady_clock::now()) {}

	~ScopedTimer()
	{
		long long dt = std::chrono::duration_cast<std::chrono::nanoseconds>(
			std::chrono::steady_clock::now() - t0).count();
		TimerStat& s = timerStats()[name];
		s.ns += dt;
		s.calls++;
		if (dt > s.maxNs) s.maxNs = dt;   // (sense std::max: windows.h defineix max)
	}
};

inline std::string informeTimers()
{
	std::ostringstream os;
	os << std::fixed << std::setprecision(3);
	os << "\n========== TIMINGS ==========\n";
	os << std::left << std::setw(28) << "pas"
	   << std::right << std::setw(9) << "crides"
	   << std::setw(13) << "total(ms)"
	   << std::setw(14) << "mitjana(us)"
	   << std::setw(12) << "max(us)" << "\n";

	for (auto it = timerStats().begin(); it != timerStats().end(); ++it)
	{
		const TimerStat& s = it->second;
		double totalMs = s.ns / 1e6;
		double mitjanaUs = (s.calls > 0) ? (s.ns / 1e3) / s.calls : 0.0;
		double maxUs = s.maxNs / 1e3;

		os << std::left << std::setw(28) << it->first
		   << std::right << std::setw(9) << s.calls
		   << std::setw(13) << totalMs
		   << std::setw(14) << mitjanaUs
		   << std::setw(12) << maxUs << "\n";
	}
	os << "=============================\n";
	return os.str();
}

#define TIMER_CAT2(a, b) a##b
#define TIMER_CAT(a, b) TIMER_CAT2(a, b)

#define TIMER(nom)        ScopedTimer TIMER_CAT(_timer_, __LINE__)(nom)
#define TIMERS_RESET()    timerStats().clear()
#define TIMERS_REPORT()   LOG(informeTimers())

#else   // Caronte / Linux: tot buit

#define TIMER(nom)
#define TIMERS_RESET()
#define TIMERS_REPORT()

#endif
