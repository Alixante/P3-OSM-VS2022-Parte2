#include "pch.h"
#include "GrafSolucio.h"


using namespace std;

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




