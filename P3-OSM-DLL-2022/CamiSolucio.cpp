#include "pch.h"
#include "CamiSolucio.h"


std::vector<Coordinate> CamiSolucio::getCamiCoords()
{
    return m_coordsNodes;
}

void CamiSolucio::addNodeId(std::string id)
{
    m_refsNodes.push_back(id);
}

void CamiSolucio::addCoords(const Coordinate& coords)
{
    m_coordsNodes.push_back(coords);
}


