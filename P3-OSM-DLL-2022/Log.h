#pragma once
// Log.h - LOG(...) escriu en una consola propia (nomes Visual Studio).
// A Caronte (Linux) LOG no fa res.
//
// Us:  LOG("Camins: " << n << "  PDIs: " << m);
//      obreConsola();   // per obrir la consola ja, sense escriure res

#if defined(_MSC_VER)

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>
#include <iostream>

inline void obreConsola()
{
	static bool oberta = false;   // 'inline' => compartit entre tots els .cpp
	if (oberta) return;
	oberta = true;

	if (AllocConsole())
	{
		FILE* f = nullptr;
		freopen_s(&f, "CONOUT$", "w", stdout);
		std::cout.clear();
	}
}

#define LOG(msg) do { obreConsola(); std::cout << msg << std::endl; } while (0)

#else

#define LOG(msg) do { } while (0)

#endif
