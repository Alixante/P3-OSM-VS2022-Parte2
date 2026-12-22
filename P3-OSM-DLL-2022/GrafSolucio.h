#pragma once
#include "pch.h"
#include <vector>
#include "Util.h" //Per la distancia ponderada
#include "CamiSolucio.h"
#include <map>
#include <climits>

using namespace std;

class GrafSolucio
{
	
	public: 

		

		void dijkstra(size_t node, size_t node2, vector<double>& dist, vector<size_t>& anterior);
		size_t minDistance(vector<double>& dist, vector<bool>& visitat);

		void construeixGraf(const std::vector<CamiSolucio*>& camins, double metresAprox = 0.1);
		
		int getNumNodes() const { return (int)m_coords.size(); }
		int getNumArestes() const { return m_numArestes; }
		Coordinate getCoord(int idx) const { return m_coords[idx]; }
		const std::vector<std::pair<int, double>>& getVeins(int idx) const { return m_adj[idx]; }
		int getIndex(const Coordinate& c) const;

	private:
		int afegirNode(const Coordinate& c);
		void afegirAresta(int a, int b, double pes);

		double m_factor = 1000000;   // multiplicador per arrodonir
		std::pair<long long, long long> calcularKey(const Coordinate& c) const;

		std::vector<Coordinate> m_coords; // index-> coordenada
		std::vector<std::vector<std::pair<int, double>>> m_adj; // index ->llista de (veí, pes)
		std::map<std::pair<long long, long long>, int> m_index;    // coordenada arrodonida ->index
		int m_numArestes = 0;
		int m_numNodes = 0;

		const double DISTMAX = (double)INT_MAX; //Cogido con pinzas, ns como esto funciona

};
