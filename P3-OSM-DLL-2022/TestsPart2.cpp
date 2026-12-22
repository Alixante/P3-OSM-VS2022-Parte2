


//Icono de CPP
//TestsPart2 - v2
// TestsPart2.cpp - Tests simples de la Part 2 (BallTree, Graf, cami mes curt)
//
// COM S'USA (dins el propi programa, sense projecte apart):
//   1. Afegeix aquest fitxer al projecte de la DLL (no necessita Log.h ni Timers.h).
//   2. A MapaRender.cpp, al constructor de MapaRender, despres de crear m_mapaBase:
//          int executaTests();      // (a dalt del fitxer, fora de la funcio)
//          ...
//          executaTests();          // TEMPORAL: treure-ho abans de lliurar
//   3. Executa el programa (F5): s'obre una consola amb els resultats.
//
// Nomes es compila a Visual Studio (_MSC_VER): a Caronte (g++) el fitxer queda buit.
//
// API de GrafSolucio que s'usa (canvia els noms aqui si els teus son diferents):
//   construeixGraf(vector<CamiSolucio*>), getNumNodes(), getNumArestes(),
//   getIndex(Coordinate) (-1 si no hi es), getCoord(int), getVeins(int) -> vector<pair<int,double>>
//
// Supòsits que potser no coincideixen amb els teus: les fulles també surten als
// recorreguts (preOrdre/inOrdre/postOrdre) i el camí va de "desde" cap a "a".
//
// FORMAT DE LA SORTIDA
//   [APROVA] expressio == valor esperat          (la comprovacio ha anat be)
//   [FALLA]  expressio
//       esperat : ...                            (el que hauria de sortir)
//       obtingut: ...                            (el que ha sortit realment)
//       detall  : ...                            (informacio extra, si n'hi ha)

#include "pch.h"   // ha de ser el primer include i fora de qualsevol #if (capçalera precompilada)

#if defined(_MSC_VER) || defined(RUN_TESTS_MAIN)

#include <iostream>
#include <fstream>

#if defined(_MSC_VER)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>

// Obre una consola per veure els resultats (nomes la primera vegada)
static void obreConsolaTests()
{
	static bool oberta = false;
	if (oberta) return;
	oberta = true;
	if (AllocConsole())
	{
		FILE* f = nullptr;
		freopen_s(&f, "CONOUT$", "w", stdout);
		std::cout.clear();
	}
}
#endif
#include <vector>
#include <list>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

#include "Common.h"
#include "Util.h"
#include "BallTree.h"
#include "GrafSolucio.h"
#include "CamiSolucio.h"
#include "MapaSolucio.h"

// Posa-ho a true quan BallTree::construirArbre ja elimini les coordenades repetides.
// Si no n'elimina, aquest test no s'acaba mai i PETA TOT EL PROGRAMA (la consola es tanca).
static const bool PROVAR_REPETITS = true;

// ---------------------------------------------------------------- mini framework
static int g_ok = 0;
static int g_fail = 0;

// Text extra opcional: si el proper CHECK falla, s'imprimeix com a "detall". Es buida despres de cada CHECK.
static std::string g_detall;

// Passar valors a text (per mostrar esperat / obtingut)
static std::string aText(long long v) { return std::to_string(v); }
static std::string aText(bool b) { return b ? "true" : "false"; }
static std::string aText(double d)
{
	std::ostringstream os;
	os << std::setprecision(12) << d;
	return os.str();
}
static std::string aText(const Coordinate& c)
{
	std::ostringstream os;
	os << std::setprecision(10) << "(" << c.lat << ", " << c.lon << ")";
	return os.str();
}

static void mostraAprova(const std::string& expr, int linia, const std::string& valor)
{
	g_ok++;
	std::cout << "  [APROVA] " << expr;
	if (!valor.empty()) std::cout << " == " << valor;
	std::cout << "   (linia " << linia << ")" << std::endl;
	g_detall.clear();
}

static void mostraFalla(const std::string& expr, int linia, const std::string& esperat, const std::string& obtingut)
{
	g_fail++;
	std::cout << "  [FALLA] " << expr << "   (linia " << linia << ")" << std::endl;
	if (!esperat.empty() || !obtingut.empty())
	{
		std::cout << "      esperat : " << esperat << std::endl;
		std::cout << "      obtingut: " << obtingut << std::endl;
	}
	if (!g_detall.empty()) std::cout << "      detall  : " << g_detall << std::endl;
	g_detall.clear();
}

// Comprovacio simple (nomes diu si va be o no)
#define CHECK(cond) do { if (cond) mostraAprova(#cond, __LINE__, ""); \
	else mostraFalla(#cond, __LINE__, "", ""); } while (0)

// Enters (obtingut, esperat)
#define CHECK_INT(obt, esp) do { long long _o = (long long)(obt), _e = (long long)(esp); \
	if (_o == _e) mostraAprova(#obt, __LINE__, aText(_e)); \
	else mostraFalla(#obt, __LINE__, aText(_e), aText(_o)); } while (0)

// Booleans (obtingut, esperat)
#define CHECK_BOOL(obt, esp) do { bool _o = (obt), _e = (esp); \
	if (_o == _e) mostraAprova(#obt, __LINE__, aText(_e)); \
	else mostraFalla(#obt, __LINE__, aText(_e), aText(_o)); } while (0)

// Decimals amb tolerancia (obtingut, esperat, eps)
#define CHECK_NEAR(obt, esp, eps) do { double _o = (obt), _e = (esp); \
	if (std::fabs(_o - _e) <= (eps)) mostraAprova(#obt, __LINE__, aText(_e)); \
	else mostraFalla(#obt, __LINE__, aText(_e), aText(_o)); } while (0)

// Coordenades (obtingut, esperat)
#define CHECK_COORD(obt, esp) do { Coordinate _o = (obt), _e = (esp); \
	if (igual(_o, _e)) mostraAprova(#obt, __LINE__, aText(_e)); \
	else mostraFalla(#obt, __LINE__, aText(_e), aText(_o)); } while (0)

// Recorreguts d'arbre: llista de boles (obtingut, esperat)
#define CHECK_LLISTA(obt, esp) do { LlistaBoles _o = (obt), _e = (esp); \
	if (iguals(_o, _e)) mostraAprova(#obt, __LINE__, "mides " + txt(mides(_o))); \
	else mostraFalla(#obt, __LINE__, aTextBoles(_e), aTextBoles(_o)); } while (0)

// Apunta cada test just abans d'executar-lo (fitxer ProgresTests.txt + finestra Sortida del VS).
// Si el programa peta, l'ultima linia es el test culpable.
static void progres(const std::string& nom)
{
	static std::ofstream f("ProgresTests.txt");      // es buida cada execucio
	f << nom << std::endl;                           // endl = es desa al moment
#if defined(_MSC_VER)
	OutputDebugStringA((nom + "\n").c_str());
#endif
}

#define TEST(nom) do { std::cout << "\n== " << nom << " ==" << std::endl; progres(nom); } while (0)

// ---------------------------------------------------------------- ajudes
static bool igual(const Coordinate& a, const Coordinate& b, double eps = 1e-9)
{
	return std::fabs(a.lat - b.lat) < eps && std::fabs(a.lon - b.lon) < eps;
}

static Coordinate C(double lat, double lon)
{
	Coordinate c = { lat, lon };
	return c;
}

// Generador pseudoaleatori simple i determinista
static unsigned int g_seed = 12345;
static double rnd01()
{
	g_seed = g_seed * 1664525u + 1013904223u;
	return (g_seed >> 8) / 16777216.0;
}

static std::vector<Coordinate> puntsAleatoris(int n, double lat0, double lon0, double ample)
{
	std::vector<Coordinate> v;
	for (int i = 0; i < n; i++)
	{
		v.push_back(C(lat0 + rnd01() * ample, lon0 + rnd01() * ample));
	}
	return v;
}

static std::vector<int> mides(const std::vector<std::list<Coordinate>>& v)
{
	std::vector<int> r;
	for (size_t i = 0; i < v.size(); i++) r.push_back((int)v[i].size());
	return r;
}

static std::string txt(const std::vector<int>& v)
{
	std::string s = "[";
	for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + std::to_string(v[i]);
	return s + "]";
}

// Llista de boles (resultat dels recorreguts)
typedef std::vector<std::list<Coordinate>> LlistaBoles;

static bool iguals(const LlistaBoles& a, const LlistaBoles& b)
{
	if (a.size() != b.size()) return false;
	for (size_t i = 0; i < a.size(); i++)
	{
		if (a[i].size() != b[i].size()) return false;
		std::list<Coordinate>::const_iterator x = a[i].begin(), y = b[i].begin();
		for (; x != a[i].end(); ++x, ++y) if (!igual(*x, *y)) return false;
	}
	return true;
}

// {[(lat, lon) (lat, lon)] [(lat, lon)] ...}
static std::string aTextBoles(const LlistaBoles& v)
{
	std::string s = "{";
	for (size_t i = 0; i < v.size(); i++)
	{
		s += (i ? " [" : "[");
		bool primer = true;
		for (std::list<Coordinate>::const_iterator it = v[i].begin(); it != v[i].end(); ++it)
		{
			s += (primer ? "" : " ") + aText(*it);
			primer = false;
		}
		s += "]";
	}
	return s + "}";
}

static std::string txtCami(const std::vector<Coordinate>& v)
{
	if (v.empty()) return "(buit)";
	std::string s;
	for (size_t i = 0; i < v.size(); i++) s += (i ? " -> " : "") + aText(v[i]);
	return s;
}

static double longitudCami(const std::vector<Coordinate>& v)
{
	double total = 0.0;
	for (size_t i = 1; i < v.size(); i++)
	{
		total += Util::DistanciaHaversine(v[i - 1], v[i]);
	}
	return total;
}

// ================================================================ BALLTREE
static void anotaError(bool& ok, std::string& detall, const std::string& missatge)
{
	if (ok) detall = missatge;        // nomes guardem el primer error
	ok = false;
}

// Recorre tot l'arbre comprovant les propietats que ha de complir qualsevol BallTree
static void comprovaBola(BallTree* b, int& fulles, bool& ok, std::string& detall)
{
	std::vector<Coordinate>& cs = b->getCoordenades();
	std::string mida = std::to_string(cs.size());

	// totes les coordenades de la bola son dins del seu radi
	for (size_t i = 0; i < cs.size(); i++)
	{
		double d = Util::DistanciaHaversine(b->getPivot(), cs[i]);
		if (d > b->getRadi() + 1e-6)
		{
			anotaError(ok, detall, "bola de " + mida + " punts: el punt " + aText(cs[i]) + " es a " + aText(d)
				+ " del pivot, mes que el radi " + aText(b->getRadi()));
		}
	}

	BallTree* e = b->getEsquerre();
	BallTree* d = b->getDreta();

	if (e == nullptr && d == nullptr)             // fulla: un unic punt
	{
		if (cs.size() != 1) anotaError(ok, detall, "fulla amb " + mida + " punts (n'ha de tenir 1)");
		fulles++;
		return;
	}
	if (e == nullptr || d == nullptr)             // o 0 fills o 2
	{
		anotaError(ok, detall, "bola de " + mida + " punts amb un sol fill");
		return;
	}

	// els fills reparteixen exactament els punts del pare
	if (e->getCoordenades().size() + d->getCoordenades().size() != cs.size())
	{
		anotaError(ok, detall, "bola de " + mida + " punts, pero els fills en tenen "
			+ std::to_string(e->getCoordenades().size()) + " + " + std::to_string(d->getCoordenades().size()));
	}
	if (e->getCoordenades().empty() || d->getCoordenades().empty())
	{
		anotaError(ok, detall, "bola de " + mida + " punts amb un fill buit");
	}

	comprovaBola(e, fulles, ok, detall);
	comprovaBola(d, fulles, ok, detall);
}

static void testBallTreeUnPunt()
{
	TEST("BallTree: un sol punt");
	BallTree t;
	std::vector<Coordinate> v;
	v.push_back(C(41.49, 2.14));
	t.construirArbre(v);

	CHECK_BOOL(t.getEsquerre() == nullptr, true);
	CHECK_BOOL(t.getDreta() == nullptr, true);
	CHECK_INT(t.getCoordenades().size(), 1);
	CHECK_COORD(t.getPivot(), C(41.49, 2.14));
	CHECK_NEAR(t.getRadi(), 0.0, 0.0);

	std::vector<std::list<Coordinate>> out;
	t.preOrdre(out);
	CHECK_INT(out.size(), 1);
}

// Cada bola ha d'usar Util::calcularPuntCentral (la funcio dels profes); les fulles, el seu unic punt
static void comprovaPivots(BallTree* b, bool& ok, std::string& detall)
{
	if (b == nullptr) return;
	std::vector<Coordinate> copia = b->getCoordenades();
	bool fulla = (b->getEsquerre() == nullptr && b->getDreta() == nullptr);
	std::string mida = std::to_string(copia.size());

	if (fulla)
	{
		if (copia.size() != 1 || !igual(b->getPivot(), copia[0]))
		{
			anotaError(ok, detall, "fulla amb " + mida + " punts: el pivot ha de ser el seu unic punt");
		}
	}
	else
	{
		Coordinate esperat = Util::calcularPuntCentral(copia);
		if (!igual(b->getPivot(), esperat))
		{
			anotaError(ok, detall, "bola de " + mida + " punts: pivot esperat " + aText(esperat)
				+ ", obtingut " + aText(b->getPivot()));
		}
	}
	comprovaPivots(b->getEsquerre(), ok, detall);
	comprovaPivots(b->getDreta(), ok, detall);
}

static void testBallTreePivot()
{
	TEST("BallTree: el pivot de cada bola es Util::calcularPuntCentral");
	std::vector<Coordinate> pts = puntsAleatoris(30, 41.49, 2.14, 0.01);
	BallTree t;
	t.construirArbre(pts);

	bool ok = true;
	std::string detall;
	comprovaPivots(&t, ok, detall);
	g_detall = detall;
	CHECK_BOOL(ok, true);

	std::vector<Coordinate> copia = pts;
	CHECK_COORD(t.getPivot(), Util::calcularPuntCentral(copia));      // arrel
}

static void testBallTreeInvariants()
{
	TEST("BallTree: 200 punts aleatoris, propietats de l'arbre");
	std::vector<Coordinate> pts = puntsAleatoris(200, 41.49, 2.14, 0.01);
	BallTree t;
	t.construirArbre(pts);

	int fulles = 0;
	bool ok = true;
	std::string detall;
	comprovaBola(&t, fulles, ok, detall);
	g_detall = detall;
	CHECK_BOOL(ok, true);
	CHECK_INT(fulles, 200);                        // una fulla per punt
	CHECK_INT(t.getCoordenades().size(), 200);
}

// Recorreguts "esperats" calculats a partir de l'estructura real de l'arbre (esquerre/dret/coordenades).
// Aixi el test no depen de quin pivot s'usi per construir-lo.
static void bolaALlista(BallTree* b, LlistaBoles& out)
{
	out.push_back(std::list<Coordinate>(b->getCoordenades().begin(), b->getCoordenades().end()));
}
static void esperaPre(BallTree* b, LlistaBoles& out)
{
	if (b == nullptr) return;
	bolaALlista(b, out); esperaPre(b->getEsquerre(), out); esperaPre(b->getDreta(), out);
}
static void esperaIn(BallTree* b, LlistaBoles& out)
{
	if (b == nullptr) return;
	esperaIn(b->getEsquerre(), out); bolaALlista(b, out); esperaIn(b->getDreta(), out);
}
static void esperaPost(BallTree* b, LlistaBoles& out)
{
	if (b == nullptr) return;
	esperaPost(b->getEsquerre(), out); esperaPost(b->getDreta(), out); bolaALlista(b, out);
}

static void testBallTreeRecorreguts()
{
	TEST("BallTree: recorreguts (pre, in, post) amb 4 punts");
	Coordinate P0 = C(41.0, 2.000), P1 = C(41.0, 2.001), P2 = C(41.0, 2.003), P3 = C(41.0, 2.010);
	std::vector<Coordinate> v;
	v.push_back(P0); v.push_back(P1); v.push_back(P2); v.push_back(P3);

	BallTree t;
	t.construirArbre(v);

	LlistaBoles pre, in, post, ePre, eIn, ePost;
	t.preOrdre(pre);
	t.inOrdre(in);
	t.postOrdre(post);
	esperaPre(&t, ePre);
	esperaIn(&t, eIn);
	esperaPost(&t, ePost);

	CHECK_LLISTA(pre, ePre);         // cada recorregut visita les boles en l'ordre correcte
	CHECK_LLISTA(in, eIn);
	CHECK_LLISTA(post, ePost);

	CHECK_INT(pre.size(), 7);        // 4 fulles + 3 boles internes (arbre binari ple)
	CHECK_INT(in.size(), 7);
	CHECK_INT(post.size(), 7);

	if (pre.size() == 7 && post.size() == 7)
	{
		CHECK_INT(pre.front().size(), 4);                  // l'arrel conté els 4 punts, en l'ordre original
		CHECK_COORD(pre.front().front(), P0);
		CHECK_COORD(pre.front().back(), P3);
		CHECK_INT(post.back().size(), 4);                  // l'arrel va primera en pre i ultima en post
		CHECK_LLISTA(LlistaBoles(1, post.back()), LlistaBoles(1, pre.front()));
	}
}

static void testNodeMesProper()
{
	TEST("BallTree: nodeMesProper contra força bruta");
	std::vector<Coordinate> pts = puntsAleatoris(200, 41.49, 2.14, 0.01);
	BallTree t;
	t.construirArbre(pts);

	std::vector<Coordinate> consultes = puntsAleatoris(100, 41.48, 2.13, 0.03);   // algunes ben lluny
	int errors = 0;
	std::string detall;
	for (size_t i = 0; i < consultes.size(); i++)
	{
		// força bruta: el punt mes proper de debò
		double millor = 1e18;
		Coordinate millorC = pts[0];
		for (size_t j = 0; j < pts.size(); j++)
		{
			double d = Util::DistanciaHaversine(consultes[i], pts[j]);
			if (d < millor) { millor = d; millorC = pts[j]; }
		}

		Coordinate Q = C(0.0, 0.0);
		Coordinate r = t.nodeMesProper(consultes[i], Q, &t);
		double dr = Util::DistanciaHaversine(consultes[i], r);

		bool esDelArbre = false;
		for (size_t j = 0; j < pts.size(); j++) if (igual(r, pts[j])) esDelArbre = true;

		bool qOk = igual(r, Q);                           // Q ha de quedar actualitzada
		if (!esDelArbre || std::fabs(dr - millor) > 1e-6 || !qOk)
		{
			if (errors == 0)
			{
				detall = "primera consulta fallida " + aText(consultes[i]) + ": esperat " + aText(millorC) + " a "
					+ aText(millor) + " km, obtingut " + aText(r) + " a " + aText(dr) + " km"
					+ (qOk ? "" : " (el parametre Q no s'ha actualitzat)")
					+ (esDelArbre ? "" : " (no es cap punt de l'arbre)");
			}
			errors++;
		}
	}
	std::cout << "  (info) " << consultes.size() << " consultes comparades amb força bruta" << std::endl;
	g_detall = detall;
	CHECK_INT(errors, 0);

	// una consulta exactament sobre un node retorna aquest node
	Coordinate Q = C(0.0, 0.0);
	CHECK_COORD(t.nodeMesProper(pts[57], Q, &t), pts[57]);

	// arbre d'un sol punt
	BallTree u;
	std::vector<Coordinate> un;
	un.push_back(C(41.49, 2.14));
	u.construirArbre(un);
	Q = C(0.0, 0.0);
	CHECK_COORD(u.nodeMesProper(C(41.5, 2.2), Q, &u), C(41.49, 2.14));
}

static void testNodeMesProperGranVolumIEscales()
{
	TEST("BallTree: nodeMesProper gran volum (500 punts) i escales europees");
	// 1) 500 punts aleatoris amb 250 consultes (algunes molt lluny)
	std::vector<Coordinate> pts = puntsAleatoris(500, 41.30, 2.00, 0.25);
	BallTree t;
	t.construirArbre(pts);

	std::vector<Coordinate> consultes = puntsAleatoris(250, 41.20, 1.90, 0.45);
	int errors = 0;
	std::string detall;
	for (size_t i = 0; i < consultes.size(); i++)
	{
		double millor = 1e18;
		Coordinate millorC = pts[0];
		for (size_t j = 0; j < pts.size(); j++)
		{
			double d = Util::DistanciaHaversine(consultes[i], pts[j]);
			if (d < millor) { millor = d; millorC = pts[j]; }
		}

		Coordinate Q = C(0.0, 0.0);
		Coordinate r = t.nodeMesProper(consultes[i], Q, &t);
		double dr = Util::DistanciaHaversine(consultes[i], r);

		bool esDelArbre = false;
		for (size_t j = 0; j < pts.size(); j++) if (igual(r, pts[j])) esDelArbre = true;
		bool qOk = igual(r, Q);

		if (!esDelArbre || std::fabs(dr - millor) > 1e-6 || !qOk)
		{
			if (errors == 0)
			{
				detall = "consulta " + std::to_string(i) + " " + aText(consultes[i]) + ": esperat "
					+ aText(millorC) + " (" + aText(millor) + " km), obtingut " + aText(r)
					+ " (" + aText(dr) + " km)";
			}
			errors++;
		}
	}
	std::cout << "  (info) " << consultes.size() << " consultes sobre " << pts.size() << " punts" << std::endl;
	g_detall = detall;
	CHECK_INT(errors, 0);

	// 2) Escala europea (estil Caronte: Barcelona, Girona, Paris, Roma)
	std::vector<Coordinate> eu;
	Coordinate bcn = C(41.4501930, 2.2448922);
	Coordinate gir = C(41.9674134, 2.8212290);
	Coordinate rom = C(41.9023349, 12.5138592);
	Coordinate par = C(48.8615587, 2.2891173);
	eu.push_back(bcn); eu.push_back(gir); eu.push_back(rom); eu.push_back(par);

	BallTree tEu;
	tEu.construirArbre(eu);

	std::vector<std::pair<Coordinate, Coordinate>> casosEu;
	casosEu.push_back(std::make_pair(C(41.5460159, 2.1196473), bcn)); // Bar Cantonada -> BCN
	casosEu.push_back(std::make_pair(C(41.9800000, 2.8300000), gir)); // prop de Girona
	casosEu.push_back(std::make_pair(C(48.8617122, 2.2893496), par)); // Artwork Femme -> Paris
	casosEu.push_back(std::make_pair(C(41.8900000, 12.4900000), rom)); // prop de Roma
	casosEu.push_back(std::make_pair(C(0.0, 0.0), bcn));              // consulta des de (0,0)

	for (size_t i = 0; i < casosEu.size(); i++)
	{
		Coordinate Q = C(0.0, 0.0);
		Coordinate r = tEu.nodeMesProper(casosEu[i].first, Q, &tEu);
		g_detall = "consulta europea " + aText(casosEu[i].first);
		CHECK_COORD(r, casosEu[i].second);
		CHECK_COORD(Q, casosEu[i].second);
	}
}

static void testNodeMesProperCasosLimit()
{
	TEST("BallTree: nodeMesProper casos limit (colineals, simetria, 2 punts, Q pre-omplerta, nullptr)");

	// 1) Punts colineals (mateixa latitud)
	std::vector<Coordinate> col;
	for (int i = 0; i < 15; i++) col.push_back(C(41.4900, 2.1000 + i * 0.0050));
	BallTree tCol;
	tCol.construirArbre(col);

	Coordinate Q = C(0.0, 0.0);
	CHECK_COORD(tCol.nodeMesProper(C(41.4900, 2.0900), Q, &tCol), col.front());
	Q = C(0.0, 0.0);
	CHECK_COORD(tCol.nodeMesProper(C(41.4900, 2.2000), Q, &tCol), col.back());
	Q = C(0.0, 0.0);
	CHECK_COORD(tCol.nodeMesProper(C(41.4902, 2.1351), Q, &tCol), col[7]); // 2.1350

	// 2) Punts equidistants (creu simetrica al voltant del centre)
	std::vector<Coordinate> creu;
	creu.push_back(C(41.5000, 2.1400));
	creu.push_back(C(41.4800, 2.1400));
	creu.push_back(C(41.4900, 2.1500));
	creu.push_back(C(41.4900, 2.1300));
	BallTree tCreu;
	tCreu.construirArbre(creu);

	Coordinate centre = C(41.4900, 2.1400);
	Q = C(0.0, 0.0);
	Coordinate rCreu = tCreu.nodeMesProper(centre, Q, &tCreu);
	double dMin = 1e18;
	for (size_t i = 0; i < creu.size(); i++)
	{
		double d = Util::DistanciaHaversine(centre, creu[i]);
		if (d < dMin) dMin = d;
	}
	CHECK_NEAR(Util::DistanciaHaversine(centre, rCreu), dMin, 1e-6);

	// 3) Arbre de 2 punts (minima divisio)
	std::vector<Coordinate> dos;
	dos.push_back(C(41.4900, 2.1400));
	dos.push_back(C(41.4910, 2.1410));
	BallTree tDos;
	tDos.construirArbre(dos);
	Q = C(0.0, 0.0);
	CHECK_COORD(tDos.nodeMesProper(C(41.4901, 2.1401), Q, &tDos), dos[0]);
	Q = C(0.0, 0.0);
	CHECK_COORD(tDos.nodeMesProper(C(41.4909, 2.1409), Q, &tDos), dos[1]);

	// 4) Q pre-omplerta amb un punt llunya i amb un punt mes proper
	Coordinate query = dos[0];
	Coordinate qLluny = C(45.0, 5.0);
	Coordinate r1 = tDos.nodeMesProper(query, qLluny, &tDos);
	CHECK_COORD(r1, dos[0]);
	CHECK_COORD(qLluny, dos[0]);

	Coordinate qExacta = dos[0];
	Coordinate r2 = tDos.nodeMesProper(query, qExacta, &tDos);
	CHECK_COORD(r2, dos[0]);
	CHECK_COORD(qExacta, dos[0]);

	// 5) Punter nul: no ha de petar i retorna Q
	Coordinate qNull = C(41.1234, 2.5678);
	Coordinate rNull = tDos.nodeMesProper(query, qNull, nullptr);
	CHECK_COORD(rNull, C(41.1234, 2.5678));
}

// Aquest test va l'ultim: si no s'eliminen els repetits la recursio no s'acaba i el programa peta
static void testBallTreeRepetits()
{
	TEST("BallTree: coordenades repetides (si peta aqui, falta eliminar-les a construirArbre)");
	std::cout.flush();
	std::vector<Coordinate> v;
	v.push_back(C(41.49, 2.14));
	v.push_back(C(41.50, 2.15));
	v.push_back(C(41.49, 2.14));
	v.push_back(C(41.50, 2.15));
	v.push_back(C(41.49, 2.14));

	BallTree t;
	t.construirArbre(v);

	int fulles = 0;
	bool ok = true;
	std::string detall;
	comprovaBola(&t, fulles, ok, detall);
	g_detall = detall;
	CHECK_BOOL(ok, true);
	CHECK_INT(fulles, 2);                          // 5 punts amb nomes 2 de diferents
	CHECK_INT(t.getCoordenades().size(), 2);
}

// ================================================================ GRAF
static CamiSolucio* mkCami(const std::vector<Coordinate>& v)
{
	CamiSolucio* c = new CamiSolucio();
	for (size_t i = 0; i < v.size(); i++)
	{
		Coordinate x = v[i];
		c->addCoords(x);
	}
	return c;
}

static void netejaCamins(std::vector<CamiSolucio*>& v)
{
	for (size_t i = 0; i < v.size(); i++) delete v[i];
	v.clear();
}

static void testGrafComparteixNodes()
{
	TEST("Graf: dos camins que es creuen comparteixen un node");
	Coordinate A = C(41.4900, 2.1400), B = C(41.4910, 2.1410), Cc = C(41.4920, 2.1420);
	Coordinate D = C(41.4890, 2.1430), E = C(41.4930, 2.1400);

	std::vector<Coordinate> c1, c2;
	c1.push_back(A); c1.push_back(B); c1.push_back(Cc);
	c2.push_back(D); c2.push_back(B); c2.push_back(E);
	std::vector<CamiSolucio*> camins;
	camins.push_back(mkCami(c1));
	camins.push_back(mkCami(c2));

	GrafSolucio g;
	g.construeixGraf(camins);

	CHECK_INT(g.getNumNodes(), 5);                 // B nomes una vegada
	CHECK_INT(g.getNumArestes(), 4);

	int iA = g.getIndex(A), iB = g.getIndex(B);
	CHECK_BOOL(iA != -1, true);
	CHECK_BOOL(iB != -1, true);
	CHECK_INT(g.getIndex(C(10.0, 10.0)), -1);      // coordenada inexistent
	if (iA != -1 && iB != -1)
	{
		CHECK_COORD(g.getCoord(iB), B);
		CHECK_INT(g.getVeins(iB).size(), 4);        // A, C, D, E

		// aresta A-B: pes = Haversine i simetrica
		double pesAB = -1, pesBA = -1;
		for (size_t k = 0; k < g.getVeins(iA).size(); k++) if (g.getVeins(iA)[k].first == iB) pesAB = g.getVeins(iA)[k].second;
		for (size_t k = 0; k < g.getVeins(iB).size(); k++) if (g.getVeins(iB)[k].first == iA) pesBA = g.getVeins(iB)[k].second;
		CHECK_NEAR(pesAB, Util::DistanciaHaversine(A, B), 1e-6);
		CHECK_NEAR(pesBA, pesAB, 0.0);              // simetrica
	}
	netejaCamins(camins);
}

static void testGrafMargeError()
{
	TEST("Graf: coordenades gairebe iguals es fusionen");
	Coordinate A = C(41.4900, 2.1400), B = C(41.4910, 2.1410);
	Coordinate B2 = C(41.4910 + 1e-9, 2.1410 + 1e-9);        // ~0.1 mm de diferencia
	Coordinate X = C(41.4920, 2.1420);

	std::vector<Coordinate> c1, c2;
	c1.push_back(A); c1.push_back(B);
	c2.push_back(B2); c2.push_back(X);
	std::vector<CamiSolucio*> camins;
	camins.push_back(mkCami(c1));
	camins.push_back(mkCami(c2));

	GrafSolucio g;
	g.construeixGraf(camins);
	CHECK_INT(g.getNumNodes(), 3);
	CHECK_INT(g.getNumArestes(), 2);
	netejaCamins(camins);

	// cap aresta d'un node cap a ell mateix
	std::vector<Coordinate> c3;
	c3.push_back(A); c3.push_back(C(41.4900 + 1e-9, 2.1400)); c3.push_back(B);
	camins.push_back(mkCami(c3));
	g.construeixGraf(camins);
	CHECK_INT(g.getNumNodes(), 2);
	CHECK_INT(g.getNumArestes(), 1);
	netejaCamins(camins);
}

static void testGrafReconstruir()
{
	TEST("Graf: tornar a construir no acumula dades");
	std::vector<Coordinate> c1;
	c1.push_back(C(41.4900, 2.1400)); c1.push_back(C(41.4910, 2.1410)); c1.push_back(C(41.4920, 2.1420));
	std::vector<CamiSolucio*> camins;
	camins.push_back(mkCami(c1));

	GrafSolucio g;
	g.construeixGraf(camins);
	g.construeixGraf(camins);
	CHECK_INT(g.getNumNodes(), 3);
	CHECK_INT(g.getNumArestes(), 2);
	netejaCamins(camins);

	g.construeixGraf(camins);                       // sense camins
	CHECK_INT(g.getNumNodes(), 0);
	CHECK_INT(g.getNumArestes(), 0);
}

// ================================================================ CAMI MES CURT
static std::string str(double d)
{
	std::ostringstream os;
	os << std::setprecision(10) << d;
	return os.str();
}

static XmlElement mkNode(const std::string& id, double lat, double lon,
	const std::vector<PAIR_ATTR_VALUE>& tags = std::vector<PAIR_ATTR_VALUE>())
{
	XmlElement e;
	e.id_element = "node";
	e.atributs.push_back(std::make_pair(std::string("id"), id));
	e.atributs.push_back(std::make_pair(std::string("lat"), str(lat)));
	e.atributs.push_back(std::make_pair(std::string("lon"), str(lon)));
	for (size_t i = 0; i < tags.size(); i++)
	{
		std::vector<PAIR_ATTR_VALUE> kv;
		kv.push_back(std::make_pair(std::string("k"), tags[i].first));
		kv.push_back(std::make_pair(std::string("v"), tags[i].second));
		e.fills.push_back(CHILD_NODE("tag", kv));
	}
	return e;
}

static XmlElement mkWay(const std::string& id, const std::vector<std::string>& refs)
{
	XmlElement e;
	e.id_element = "way";
	e.atributs.push_back(std::make_pair(std::string("id"), id));
	for (size_t i = 0; i < refs.size(); i++)
	{
		std::vector<PAIR_ATTR_VALUE> a;
		a.push_back(std::make_pair(std::string("ref"), refs[i]));
		e.fills.push_back(CHILD_NODE("nd", a));
	}
	std::vector<PAIR_ATTR_VALUE> kv;
	kv.push_back(std::make_pair(std::string("k"), std::string("highway")));
	kv.push_back(std::make_pair(std::string("v"), std::string("residential")));
	e.fills.push_back(CHILD_NODE("tag", kv));
	return e;
}

static std::vector<std::string> refs(const std::string& a, const std::string& b)
{
	std::vector<std::string> r;
	r.push_back(a); r.push_back(b);
	return r;
}

static std::vector<PAIR_ATTR_VALUE> tagsPdi(const std::string& nom)
{
	std::vector<PAIR_ATTR_VALUE> t;
	t.push_back(std::make_pair(std::string("name"), nom));
	t.push_back(std::make_pair(std::string("shop"), std::string("bakery")));
	return t;
}

static PuntDeInteresBase* trobaPdi(std::vector<PuntDeInteresBase*>& v, const std::string& nom)
{
	for (size_t i = 0; i < v.size(); i++) if (v[i]->getName() == nom) return v[i];
	return nullptr;
}

static int posicio(const std::vector<Coordinate>& v, const Coordinate& c)
{
	for (size_t i = 0; i < v.size(); i++) if (igual(v[i], c, 1e-7)) return (int)i;
	return -1;
}

static void testCamiMesCurt()
{
	TEST("MapaSolucio: buscaCamiMesCurt");
	//   n1 ---- n2 ---- n3        carrer directe (via n2), amb dos trams (way1, way2)
	//    \              /
	//     n4 ----------           desviament molt mes llarg (way3, way4)
	//   PoiA a prop de n1, PoiB a prop de n3.
	//   n7 -- n8 : illa desconnectada, amb PoiLluny a prop de n7.
	Coordinate n1 = C(41.4900, 2.1400), n2 = C(41.4900, 2.1410), n3 = C(41.4900, 2.1420), n4 = C(41.4950, 2.1410);

	std::vector<XmlElement> xml;
	xml.push_back(mkNode("1", n1.lat, n1.lon));
	xml.push_back(mkNode("2", n2.lat, n2.lon));
	xml.push_back(mkNode("3", n3.lat, n3.lon));
	xml.push_back(mkNode("4", n4.lat, n4.lon));
	xml.push_back(mkNode("7", 41.4800, 2.1300));
	xml.push_back(mkNode("8", 41.4800, 2.1310));
	xml.push_back(mkNode("10", 41.4901, 2.1399, tagsPdi("PoiA")));
	xml.push_back(mkNode("11", 41.4901, 2.1421, tagsPdi("PoiB")));
	xml.push_back(mkNode("12", 41.4801, 2.1299, tagsPdi("PoiLluny")));
	xml.push_back(mkWay("101", refs("1", "2")));
	xml.push_back(mkWay("102", refs("2", "3")));
	xml.push_back(mkWay("103", refs("1", "4")));
	xml.push_back(mkWay("104", refs("4", "3")));
	xml.push_back(mkWay("105", refs("7", "8")));

	MapaSolucio m;
	m.parsejaXmlElements(xml);

	std::vector<PuntDeInteresBase*> pdis;
	m.getPdis(pdis);
	CHECK_INT(pdis.size(), 3);
	PuntDeInteresBase* pA = trobaPdi(pdis, "PoiA");
	PuntDeInteresBase* pB = trobaPdi(pdis, "PoiB");
	PuntDeInteresBase* pL = trobaPdi(pdis, "PoiLluny");
	CHECK_BOOL(pA != nullptr && pB != nullptr && pL != nullptr, true);
	if (pA == nullptr || pB == nullptr || pL == nullptr) return;

	// A -> B: ha de passar per n1, n2, n3 i no per n4
	CamiBase* cami = m.buscaCamiMesCurt(pA, pB);
	CHECK_BOOL(cami != nullptr, true);
	if (cami != nullptr)
	{
		std::vector<Coordinate> cs = cami->getCamiCoords();
		std::cout << "  cami esperat (A->B): passa en ordre per " << aText(n1) << " -> " << aText(n2)
			<< " -> " << aText(n3) << ", sense passar per " << aText(n4) << std::endl;
		std::cout << "  cami obtingut      : " << txtCami(cs) << std::endl;

		int p1 = posicio(cs, n1), p2 = posicio(cs, n2), p3 = posicio(cs, n3);
		g_detall = "cami obtingut: " + txtCami(cs);
		CHECK_BOOL(p1 != -1 && p2 != -1 && p3 != -1, true);
		g_detall = "cami obtingut: " + txtCami(cs);
		CHECK_BOOL(posicio(cs, n4) == -1, true);
		g_detall = "posicions obtingudes: n1=" + std::to_string(p1) + " n2=" + std::to_string(p2) + " n3=" + std::to_string(p3);
		CHECK_BOOL(p1 < p2 && p2 < p3, true);        // de "desde" cap a "a"
	}

	// B -> A: el mateix camí (graf no dirigit), sense n4
	CamiBase* invers = m.buscaCamiMesCurt(pB, pA);
	CHECK_BOOL(invers != nullptr, true);
	if (invers != nullptr)
	{
		std::vector<Coordinate> cs = invers->getCamiCoords();
		std::cout << "  cami esperat (B->A): passa per " << aText(n2) << " i no per " << aText(n4) << std::endl;
		std::cout << "  cami obtingut      : " << txtCami(cs) << std::endl;
		g_detall = "cami obtingut: " + txtCami(cs);
		CHECK_BOOL(posicio(cs, n2) != -1, true);
		g_detall = "cami obtingut: " + txtCami(cs);
		CHECK_BOOL(posicio(cs, n4) == -1, true);
	}

	// Casos limit: no han de petar. La resposta exacta la decideixes tu.
	CamiBase* mateix = m.buscaCamiMesCurt(pA, pA);
	std::cout << "  (info) mateix punt -> " << (mateix ? "cami amb " + std::to_string(mateix->getCamiCoords().size()) + " coordenades" : std::string("nullptr")) << std::endl;
	CamiBase* sense = m.buscaCamiMesCurt(pA, pL);
	std::cout << "  (info) sense cami   -> " << (sense ? "cami amb " + std::to_string(sense->getCamiCoords().size()) + " coordenades" : std::string("nullptr")) << std::endl;
	CHECK(true);   // si arriba aqui no ha petat

	// carregar un altre mapa no ha d'acumular dades del primer
	m.parsejaXmlElements(xml);
	std::vector<PuntDeInteresBase*> pdis2;
	m.getPdis(pdis2);
	CHECK_INT(pdis2.size(), 3);
	CamiBase* altra = m.buscaCamiMesCurt(trobaPdi(pdis2, "PoiA"), trobaPdi(pdis2, "PoiB"));
	CHECK_BOOL(altra != nullptr, true);
}

static void testCamiMesCurtXarxaComplexa()
{
	TEST("MapaSolucio: buscaCamiMesCurt xarxa amb cicles, carrerons sense sortida i rutes alternatives");
	// Graella 3x3 (n1..n9) + node n10 (carrer sense sortida des de n5)
	//   n1 -- n2 -- n3
	//   |     |     |
	//   n4 -- n5 -- n6
	//   |     |     |
	//   n7 -- n8 -- n9
	//         |
	//        n10 (cul-de-sac)
	// Desviament molt llarg per fora: n1 -- n11 -- n9
	Coordinate n[12];
	n[1] = C(41.4920, 2.1400); n[2] = C(41.4920, 2.1410); n[3] = C(41.4920, 2.1420);
	n[4] = C(41.4910, 2.1400); n[5] = C(41.4910, 2.1410); n[6] = C(41.4910, 2.1420);
	n[7] = C(41.4900, 2.1400); n[8] = C(41.4900, 2.1410); n[9] = C(41.4900, 2.1420);
	n[10] = C(41.4915, 2.1415); // carrer sense sortida des de n5
	n[11] = C(41.4990, 2.1490); // ruta exterior molt mes llarga

	std::vector<XmlElement> xml;
	for (int i = 1; i <= 11; i++) xml.push_back(mkNode(std::to_string(i), n[i].lat, n[i].lon));

	xml.push_back(mkNode("100", 41.49205, 2.13995, tagsPdi("Inici")));
	xml.push_back(mkNode("101", 41.48995, 2.14205, tagsPdi("Desti")));
	xml.push_back(mkNode("102", 41.49152, 2.14152, tagsPdi("CulDeSac")));

	// Arestes horitzontals
	xml.push_back(mkWay("201", refs("1", "2"))); xml.push_back(mkWay("202", refs("2", "3")));
	xml.push_back(mkWay("203", refs("4", "5"))); xml.push_back(mkWay("204", refs("5", "6")));
	xml.push_back(mkWay("205", refs("7", "8"))); xml.push_back(mkWay("206", refs("8", "9")));
	// Arestes verticals
	xml.push_back(mkWay("207", refs("1", "4"))); xml.push_back(mkWay("208", refs("4", "7")));
	xml.push_back(mkWay("209", refs("2", "5"))); xml.push_back(mkWay("210", refs("5", "8")));
	xml.push_back(mkWay("211", refs("3", "6"))); xml.push_back(mkWay("212", refs("6", "9")));
	// Cul-de-sac i ruta llarga
	xml.push_back(mkWay("213", refs("5", "10")));
	xml.push_back(mkWay("214", refs("1", "11")));
	xml.push_back(mkWay("215", refs("11", "9")));

	MapaSolucio m;
	m.parsejaXmlElements(xml);
	std::vector<PuntDeInteresBase*> pdis;
	m.getPdis(pdis);
	PuntDeInteresBase* pI = trobaPdi(pdis, "Inici");
	PuntDeInteresBase* pD = trobaPdi(pdis, "Desti");
	PuntDeInteresBase* pC = trobaPdi(pdis, "CulDeSac");
	CHECK_BOOL(pI != nullptr && pD != nullptr && pC != nullptr, true);
	if (!pI || !pD || !pC) return;

	// Inici (n1) -> Desti (n9): distancia minima = 4 trams de graella, sense passar per n11 ni n10
	CamiBase* c1 = m.buscaCamiMesCurt(pI, pD);
	CHECK_BOOL(c1 != nullptr, true);
	if (c1 != nullptr)
	{
		std::vector<Coordinate> cs = c1->getCamiCoords();
		CHECK_BOOL(posicio(cs, n[1]) != -1 && posicio(cs, n[9]) != -1, true);
		CHECK_BOOL(posicio(cs, n[11]) == -1, true);
		CHECK_BOOL(posicio(cs, n[10]) == -1, true);

		double distEsperada =
			Util::DistanciaHaversine(n[1], n[2]) + Util::DistanciaHaversine(n[2], n[3]) +
			Util::DistanciaHaversine(n[3], n[6]) + Util::DistanciaHaversine(n[6], n[9]);
		g_detall = "cami obtingut: " + txtCami(cs);
		CHECK_NEAR(longitudCami(cs), distEsperada, 1e-4);
	}

	// Desti (n9) -> CulDeSac (n10): ha de passar per n5 i acabar a n10
	CamiBase* c2 = m.buscaCamiMesCurt(pD, pC);
	CHECK_BOOL(c2 != nullptr, true);
	if (c2 != nullptr)
	{
		std::vector<Coordinate> cs = c2->getCamiCoords();
		int p9 = posicio(cs, n[9]), p5 = posicio(cs, n[5]), p10 = posicio(cs, n[10]);
		CHECK_BOOL(p9 != -1 && p5 != -1 && p10 != -1, true);
		CHECK_BOOL(p9 < p5 && p5 < p10, true);
	}
}

static void testCamiMesCurtCasosLimit()
{
	TEST("MapaSolucio: buscaCamiMesCurt casos limit (cadena llarga, mateix node, nullptr, illes)");
	// Cadena lineal de 15 nodes en un sol way
	std::vector<XmlElement> xml;
	std::vector<std::string> refCadena;
	std::vector<Coordinate> coordsCadena;
	for (int i = 0; i < 15; i++)
	{
		Coordinate pt = C(41.4900, 2.1000 + i * 0.0010);
		coordsCadena.push_back(pt);
		std::string id = std::to_string(i + 1);
		xml.push_back(mkNode(id, pt.lat, pt.lon));
		refCadena.push_back(id);
	}
	xml.push_back(mkWay("500", refCadena));

	// Segona illa desconnectada
	xml.push_back(mkNode("50", 41.5500, 2.2000));
	xml.push_back(mkNode("51", 41.5500, 2.2010));
	xml.push_back(mkWay("501", refs("50", "51")));

	// POIs: Start i StartBis a prop del node 1; End a prop del node 15; Illa a prop del node 50
	xml.push_back(mkNode("600", 41.49001, 2.10001, tagsPdi("Start")));
	xml.push_back(mkNode("601", 41.49002, 2.09999, tagsPdi("StartBis")));
	xml.push_back(mkNode("602", 41.49001, 2.11401, tagsPdi("End")));
	xml.push_back(mkNode("603", 41.55001, 2.20001, tagsPdi("Illa")));

	MapaSolucio m;
	m.parsejaXmlElements(xml);
	std::vector<PuntDeInteresBase*> pdis;
	m.getPdis(pdis);
	PuntDeInteresBase* pStart = trobaPdi(pdis, "Start");
	PuntDeInteresBase* pStartBis = trobaPdi(pdis, "StartBis");
	PuntDeInteresBase* pEnd = trobaPdi(pdis, "End");
	PuntDeInteresBase* pIlla = trobaPdi(pdis, "Illa");
	CHECK_BOOL(pStart && pStartBis && pEnd && pIlla, true);
	if (!pStart || !pStartBis || !pEnd || !pIlla) return;

	// 1) Cadena de 15 nodes en ordre (Start -> End)
	CamiBase* camiCadena = m.buscaCamiMesCurt(pStart, pEnd);
	CHECK_BOOL(camiCadena != nullptr, true);
	if (camiCadena != nullptr)
	{
		std::vector<Coordinate> cs = camiCadena->getCamiCoords();
		bool ordreOk = true;
		int prevPos = -1;
		for (size_t i = 0; i < coordsCadena.size(); i++)
		{
			int p = posicio(cs, coordsCadena[i]);
			if (p == -1 || p <= prevPos) { ordreOk = false; break; }
			prevPos = p;
		}
		g_detall = "cami cadena: " + txtCami(cs);
		CHECK_BOOL(ordreOk, true);
	}

	// 2) Dos POIs diferents que apunten al mateix node-cami (no ha de petar)
	CamiBase* mateixNode = m.buscaCamiMesCurt(pStart, pStartBis);
	std::cout << "  (info) mateix node -> " << (mateixNode ? "cami amb " + std::to_string(mateixNode->getCamiCoords().size()) + " coordenades" : std::string("nullptr")) << std::endl;

	// 3) Illa desconnectada (no ha de petar)
	CamiBase* illa = m.buscaCamiMesCurt(pStart, pIlla);
	std::cout << "  (info) illa desconnectada -> " << (illa ? "cami amb " + std::to_string(illa->getCamiCoords().size()) + " coordenades" : std::string("nullptr")) << std::endl;

	// 4) Punters nuls (no ha de petar)
	CamiBase* n1 = m.buscaCamiMesCurt(nullptr, pEnd);
	CamiBase* n2 = m.buscaCamiMesCurt(pStart, nullptr);
	CamiBase* n3 = m.buscaCamiMesCurt(nullptr, nullptr);
	(void)n1; (void)n2; (void)n3;
	CHECK(true);
}

// ================================================================ executaTests
static int executaTestsInterns()
{
	g_ok = 0;
	g_fail = 0;
	g_seed = 12345;
	g_detall.clear();

	testBallTreeUnPunt();
	testBallTreePivot();
	testBallTreeInvariants();
	testBallTreeRecorreguts();
	testNodeMesProper();
	testNodeMesProperGranVolumIEscales();
	testNodeMesProperCasosLimit();

	testGrafComparteixNodes();
	testGrafMargeError();
	testGrafReconstruir();

	testCamiMesCurt();
	testCamiMesCurtXarxaComplexa();
	testCamiMesCurtCasosLimit();

	if (PROVAR_REPETITS)
	{
		testBallTreeRepetits();     // l'ultim: si falta eliminar repetits, peta el programa
	}
	else
	{
		std::cout << "\n[saltat] test de repetits (posa PROVAR_REPETITS = true quan l'hagis implementat)" << std::endl;
	}

	std::cout << "\n=============================\n"
		<< g_ok << " comprovacions OK, " << g_fail << " FALLADES" << std::endl;
	return g_fail;
}

// Executa els tests i en mostra el resultat de tres maneres, perque alguna sempre es vegi:
//   1) una finestra amb el resum, 2) la consola, 3) el fitxer ResultatsTests.txt
int executaTests()
{
	// Captura tot el que escriuen els tests
	std::ostringstream buffer;
	std::streambuf* anterior = std::cout.rdbuf(buffer.rdbuf());
	int fallades = executaTestsInterns();
	std::cout.rdbuf(anterior);
	std::string text = buffer.str();

	// Resum per a la finestra: les linies [FALLA] amb les seves linies "esperat/obtingut/detall"
	std::string resum;
	std::string ultima;
	int n = 0;
	bool enFalla = false;
	std::istringstream is(text);
	std::string linia;
	while (std::getline(is, linia))
	{
		if (linia.find("comprovacions OK") != std::string::npos) ultima = linia;

		if (linia.find("[FALLA]") != std::string::npos)
		{
			enFalla = true;
			n++;
		}
		else if (!(enFalla && linia.compare(0, 6, "      ") == 0))
		{
			enFalla = false;
		}

		if (enFalla && n <= 12)
		{
			if (linia.size() > 170) linia = linia.substr(0, 170) + "...";
			resum += linia + "\n";
		}
	}
	if (n > 12) resum += "... i " + std::to_string(n - 12) + " fallades mes\n";
	if (resum.empty()) resum = "Cap fallada.\n";
	resum = ultima + "\n\n" + resum;

#if defined(_MSC_VER)
	std::ofstream f("ResultatsTests.txt");
	f << text;
	f.close();

	char ruta[MAX_PATH] = "";
	GetFullPathNameA("ResultatsTests.txt", MAX_PATH, ruta, nullptr);
	resum += std::string("\nDetall complet a:\n") + ruta;

	obreConsolaTests();
	std::cout << text << std::flush;
	MessageBoxA(NULL, resum.c_str(), "Tests Part 2", MB_OK | MB_TOPMOST);
#else
	std::cout << text << std::flush;
#endif
	return fallades;
}

#ifdef RUN_TESTS_MAIN
int main() { return executaTests(); }
#endif

#endif // _MSC_VER || RUN_TESTS_MAIN
