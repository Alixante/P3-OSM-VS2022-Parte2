#include "pch.h"
#include "GrafSolucio.h"


using namespace std;

void GrafSolucio::dijkstra(size_t node, std::vector<double>& dist)
{
	dist.resize(m_numNodes, DISTMAX);
	vector<bool> visitat(m_numNodes, false);
	dist[node] = 0;
	for (size_t count = 0; count < m_numNodes - 1; count++)
	{
		size_t posVeiAct = minDistance(dist, visitat);
		visitat[posVeiAct] = true;
		for (const auto& vei : m_adj[posVeiAct])
		{
			size_t posVei = vei.first;
			double pes = vei.second;
			if (!visitat[posVei])
			{
				if (dist[posVeiAct] != DISTMAX && dist[posVeiAct] + pes < dist[posVei]) { dist[posVei] = dist[posVeiAct] + pes; }
			}
		}
	}
}

size_t GrafSolucio::minDistance(vector<double>& dist, vector<bool>& visitat)
{
	// Initialize min value
	int min = DISTMAX;
	size_t minIndex = -1;
	for (size_t posVei = 0; posVei < m_numNodes; posVei++)
		if (!visitat[posVei] && dist[posVei] <= min)
		{
			min = dist[posVei];
			minIndex = posVei;
		}
	return minIndex;
}

void GrafSolucio::construeixGraf(const std::vector<CamiSolucio*>& camins, double metresAprox)
{
	m_factor = 111320.0 / metresAprox; //un grau son 111320 metres aprox crec
	m_coords.clear();
	m_adj.clear();
	m_index.clear();
	m_numArestes = 0;

	for (size_t i = 0; i < camins.size(); i++)
	{
		std::vector<Coordinate> coords = camins[i]->getCamiCoords();

		int anterior = -1;
		for(size_t j = 0; j < coords.size(); j++)
		{
			int actual = afegirNode(coords[j]);
			m_numNodes++;

			if (anterior != -1 && anterior != actual)
			{
				//Algo falla aqui, acc
				afegirAresta(anterior, actual, Util::DistanciaHaversine(m_coords[anterior], m_coords[actual]));
			}
			anterior = actual;
		}
	}
}

int GrafSolucio::getIndex(const Coordinate& c) const
{
	auto it = m_index.find(calcularKey(c));
	if (it == m_index.end())
	{
		return -1;
	}
	return it->second;
}

int GrafSolucio::afegirNode(const Coordinate& c)
{
	int index = getIndex(c);
	if (index != -1)
	{
		return index;
	}
	index = (int)m_coords.size();
	m_coords.push_back(c);
	m_adj.push_back(std::vector<std::pair<int, double>>());
	m_index[calcularKey(c)] = index;
	return index;
}

void GrafSolucio::afegirAresta(int a, int b, double pes)
{
	m_adj[a].push_back(std::make_pair(b, pes));
	m_adj[b].push_back(std::make_pair(a, pes));
	m_numArestes++;
}

std::pair<long long, long long> GrafSolucio::calcularKey(const Coordinate& c) const
{
	return std::make_pair(std::llround(c.lat * m_factor), std::llround(c.lon * m_factor));
}




