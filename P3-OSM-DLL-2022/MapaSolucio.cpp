// NEW PART 2

//#include "Log.h"
//#include "Timers.h"


#include "pch.h"
#include "MapaSolucio.h"


#include "Util.h"
#include "Common.h"
#include <vector>

#include "PuntDeInteresBase.h"
#include "PuntDeInteresBotigaSolucio.h"
#include "PuntDeInteresRestaurantSolucio.h"

#include "CamiBase.h"
#include "CamiSolucio.h"
#include <vector>


#include <iostream>

// Pots esborrar tot aquest fitxer i utilitzar el teu si ho veus oportu.



CamiBase * MapaSolucio::buscaCamiMesCurt(PuntDeInteresBase *desde, PuntDeInteresBase *a) {

	CamiSolucio* resultat = new CamiSolucio();

	std::vector<Coordinate> cami;

	if (desde == nullptr || a == nullptr)
	{
		return resultat;
	}

	Coordinate coordA{ 0.0, 0.0 };
	coordA = m_ballTree->nodeMesProper(desde->getCoord(), coordA, m_ballTree);
	Coordinate coordB{ 0.0, 0.0 };
	coordB = m_ballTree->nodeMesProper(a->getCoord(), coordB, m_ballTree);

	int posA = m_graf->getIndex(coordA);
	int posB = m_graf->getIndex(coordB);

	if ((posA != -1) && (posB != -1))
	{
		std::vector<size_t> anterior;
		std::vector<double> vDist;
		m_graf->dijkstra(posA, posB, vDist, anterior);

		//SI SON EL MATEIX TORNAR A (edge case)
		if (posA == posB)
		{
			resultat->addCoords(m_graf->getCoord(posA));
			return resultat;
		}

		//SI NO EXISTEIX, RETURN PER EVITAR SORTIDA DE VECTOR, TORBATD ESPRES DE UN RATO DE DEBUGGING
		if (vDist[posB] == (double)INT_MAX || anterior[posB] == -1)
		{
			return resultat; // sin camino
		}

		int it = posB;
		cami.push_back(m_graf->getCoord(posB));
		//resultat->addCoords(m_graf->getCoord(posB));

		while (it != posA)
		{
			it = anterior[it];
			//resultat->addCoords(m_graf->getCoord(it));
			cami.push_back(m_graf->getCoord(it));
		}
		//cami.push_back(m_graf->getCoord(posA));

		//Invertir vector (buscat)
		std::reverse(cami.begin(), cami.end());
		for (int i = 0; i < cami.size(); i++)
		{
			resultat->addCoords(cami[i]);
		}
	}
	return resultat;
}

void MapaSolucio::addAllNodesTovector(std::vector<CamiSolucio*> camins)
{
	for (int i = 0; i < camins.size(); i++)
	{
		std::vector<Coordinate> cami = camins[i]->getCamiCoords();
		for (int j = 0; j < cami.size(); j++)
		{
			m_nodesViaCoords.push_back(cami[j]);
		}
	}
}



















void MapaSolucio::getPdis(std::vector<PuntDeInteresBase*>& pdis) //Pasar puntos de interes a mapa solución
{
	pdis.clear();
	for (auto it = m_puntsInteres.begin();it != m_puntsInteres.end();it++) {
		pdis.push_back(it->second);
	}
}


//void MapaSolucio::getCamins(std::vector<CamiSolucio*>& cami)
void MapaSolucio::getCamins(std::vector<CamiBase*>& cami)
{
	cami.clear();

	for (int i = 0; i < m_camins.size(); i++)
	{
		cami.push_back(m_camins[i]);
	}
}

/// <summary>
/// Passa per tots els elements del xml i els guarda en les seves estructures de dades depenent del tipus que son
/// </summary>
/// <param name="xmlElements">Llista de <see cref="XmlElement"/></param>
void MapaSolucio::parsejaXmlElements(std::vector<XmlElement>& xmlElements)
{
	//Primer pass per trobar les fer a camins
	//afegirem tots a m_puntsInteres i despres afegirem als camins
	//Anirem pels camins d'un en un, treient les refs de m_puntsInteres i afegintlos a 
	//TIMER("TOTAL parseja");
	for (size_t i = 0; i < m_camins.size(); i++) delete m_camins[i];
	m_camins.clear();
	m_puntsInteres.clear();
	m_nodesVia.clear();
	m_nodesViaCoords.clear();

	if (m_graf != nullptr)
	{
		delete m_graf;
	}
	if (m_ballTree != nullptr)
	{
		delete m_ballTree;
	}

	std::vector<XmlElement>::iterator it;
	for (auto it = xmlElements.begin(); it != xmlElements.end(); ++it)
	{
		if (it->id_element == "way")
		{
			//TIMER("insertCami");
			insertCami(*it);
		}
		else if (it->id_element == "node")
		{
			{
				//TIMER("insertNode");
				insertNode(*it);
			}

			bool pdi;
			{
				//TIMER("isPdis");
				pdi = isPdis(it);
			}

			if (pdi)
			{
				//TIMER("insertPdis");
				insertPdis(*it);
			}
		}
	}

	{
		//TIMER("processNodesIntoCamins");
		processNodesIntoCamins();
	}
	//TIMERS_REPORT();
	addAllNodesTovector(m_camins);

	m_graf = new GrafSolucio();
	m_graf->construeixGraf(m_camins);

	m_ballTree = new BallTree();
	m_ballTree->construirArbre(m_nodesViaCoords);
	//LOG("Nodes via: " << m_nodesVia.size() << "	Camins: " << m_camins.size() << "  PDIs : " << m_puntsInteres.size());

}

/// @brief Revisa si el element passat es un punt de interes
/// @param Apuntador a iterador de XmlElement pel element que volem verificar
/// @return true si es un punt de interes
bool MapaSolucio::isPdis(std::vector<XmlElement>::iterator it)
{
	for (int i = 0; i < it->fills.size(); i++)
	{
		std::pair<std::string, std::string> valorTag =
			Util::kvDeTag(it->fills[i].second);
		if (valorTag.first == "name")
		{
			for (int i = 0; i < it->fills.size(); i++)
			{
				std::pair<std::string, std::string> valorTag =
					Util::kvDeTag(it->fills[i].second);

				if (valorTag.first == "highway" || valorTag.first == "public_transport"
					|| valorTag.first == "entrance" || valorTag.first == "access")
				{
					return false;
				}
			}
			return true;
		}
	}
	return false;
}

/// <summary>
/// Inserta els punts de interes creant la seva classe respectiva a m_puntsInteres
/// </summary>
/// <param name="x"></param>
void MapaSolucio::insertPdis(XmlElement& x)
{

	PuntDeInteresBase* pdis = nullptr;
	std::string ref = extractValueAtribut(x, "id");
	//Separar botiga de restaurant

	if (findValueFills(x, "amenity"))
	{
		pdis = constructRestaurant(x);
	}
	else if (findValueFills(x, "shop"))
	{
		pdis = constructBotiga(x);
	}

	if (pdis != nullptr) {
		m_puntsInteres.insert(std::make_pair(ref, pdis));
	}
}

/// @brief Inserta un camí a m_camins, que són els "wrappers" que enmagatzemen els ids dels nodes de cami
/// @param x -> Apuntador a XmlElement
void MapaSolucio::insertCami(XmlElement& x)
{
	// Nomes highway
	if (!findValueFills(x, "highway"))
	{
		return;
	}

	CamiSolucio* cSolucio = new CamiSolucio();

	for (size_t i = 0; i < x.fills.size(); i++)
	{
		if (x.fills[i].first == "nd")
		{
			// El <nd> te un sol atribut: ("ref", "id"). No es un tag k/v.
			for (size_t j = 0; j < x.fills[i].second.size(); j++)
			{
				if (x.fills[i].second[j].first == "ref")
				{
					cSolucio->addNodeId(x.fills[i].second[j].second);
				}
			}
		}
	}

	m_camins.push_back(cSolucio);
}

void MapaSolucio::insertNode(XmlElement& x)
{
	//AÑADE EL NODO CON SU REF COMO KEY Y SUS COORDS COMO VALOR A m_nodesVIa de MapaSolucio
	std::string id = extractValueAtribut(x, "id");

	Coordinate coords;

	double lat = std::stod(extractValueAtribut(x, "lat"));
	double lon = std::stod(extractValueAtribut(x, "lon"));

	coords.lat = lat;
	coords.lon = lon;


	std::pair<std::string, Coordinate> nodo;

	nodo.first = id;
	nodo.second = coords;

	m_nodesVia.insert(nodo);
}

void MapaSolucio::processNodesIntoCamins()
{
	// RECORRE TODOS LOS CAMINOS EN m_camins. 
	// MIRA LAS REFS DE TODOS LOS NODOS GUARDADOS EN m_refsNodes de CamiSolucio,
	// LOS BUSCA EN m_nodesVia de MapaSOlucio USANDO EL REF, Y LOS METE EN m_coordsNodes de CamiSolucio
	Coordinate coords;
	for (int i = 0; i < m_camins.size(); i++)
	{
		const std::vector<std::string>& refNodes = m_camins[i]->getRefsNodes();
		for (int j = 0; j < refNodes.size(); j++)
		{
			auto it = m_nodesVia.find(refNodes[j]);
			if (it != m_nodesVia.end()) {
				coords = it->second;
				m_camins[i]->addCoords(coords);
			}
			else {
			}
		}
	}

	

}

PuntDeInteresBotigaSolucio* MapaSolucio::constructBotiga(XmlElement& x)
{

	std::string name = extractValueFills(x, "name");
	Coordinate coords = extractCoordinates(x);
	std::string shopValue = extractValueFills(x, "shop");
	std::string opening_hours;
	std::string wheelchairValue;
	bool wheelchair = false;


	findValueFills(x, "wheelchair", wheelchairValue);
	findValueFills(x, "opening_hours", opening_hours);

	if (wheelchairValue == "yes")
	{
		wheelchair = true;
	}

	return new PuntDeInteresBotigaSolucio(shopValue, opening_hours,
		wheelchair, coords, name);
}

PuntDeInteresRestaurantSolucio* MapaSolucio::constructRestaurant(XmlElement& x)
{
	std::string name = extractValueFills(x, "name");
	Coordinate coords = extractCoordinates(x);
	std::string tipusCuina;
	std::string wheelchairValue;
	bool wheelchair = false;

	findValueFills(x, "wheelchair", wheelchairValue);
	findValueFills(x, "cuisine", tipusCuina);

	if (wheelchairValue == "yes")
	{
		wheelchair = true;
	}

	return new PuntDeInteresRestaurantSolucio(tipusCuina, wheelchair, coords, name);
}

bool MapaSolucio::findValueAtribut(XmlElement& x, const std::string& searchString, std::string& outStr)
{
	for (int i = 0; i < x.atributs.size(); i++)
	{
		if (x.atributs[i].first == searchString)
		{
			outStr = x.atributs[i].second;
			return true;
		}
	}
	return false;
}

bool MapaSolucio::findValueFills(XmlElement& x, const std::string& searchString, const std::string& referencia)
{
	for (int i = 0; i < x.fills.size(); i++) {
		// Iterem i avaluem tots els fills que son tags
		if (x.fills[i].first == "tag") {
			// Emmagatzemem el valor d’aquest tag
			std::pair<std::string, std::string> valorTag =
				Util::kvDeTag(x.fills[i].second);
			// Comprovem que es el tag que busquem
			if (valorTag.first == searchString) {
				return true;
			}
		}
		else if (x.fills[i].first == "nd")
		{
			for (int j = 0; j < x.fills[i].second.size(); j++)
			{
				if (x.fills[i].second[j].first == "ref" && x.fills[i].second[j].second == referencia)
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool MapaSolucio::findValueFills(XmlElement& x, const std::string& searchString, std::string& outStr, const std::string& referencia)
{
	for (int i = 0; i < x.fills.size(); i++) {
		// Iterem i avaluem tots els fills que son tags
		if (x.fills[i].first == "tag") {
			// Emmagatzemem el valor d’aquest tag
			std::pair<std::string, std::string> valorTag =
				Util::kvDeTag(x.fills[i].second);
			// Comprovem que es el tag que busquem
			if (valorTag.first == searchString) {
				outStr = valorTag.second;
				return true;
			}
		}
		else if (x.fills[i].first == "nd")
		{
			for (int j = 0; j < x.fills[i].second.size(); j++)
			{
				if (x.fills[i].second[j].first == "ref" && x.fills[i].second[j].second == referencia)
				{
					outStr = referencia;
					return true;
				}
			}
		}
	}
	return false;
}

std::string MapaSolucio::extractValueAtribut(XmlElement& x, const std::string& searchString)
{
	for (int i = 0; i < x.atributs.size(); i++)
	{
		if (x.atributs[i].first == searchString)
		{
			return x.atributs[i].second;
		}
	}
	return "0";
}


std::string MapaSolucio::extractValueFills(XmlElement& x, const std::string& searchString, const std::string& referencia)
{
	for (int i = 0; i < x.fills.size(); i++) {
		// Iterem i avaluem tots els fills que son tags
		if (x.fills[i].first == "tag") {
			//no todos son tag

			// Emmagatzemem el valor d’aquest tag
			std::pair<std::string, std::string> valorTag =
				Util::kvDeTag(x.fills[i].second);
			// Comprovem que es el tag que busquem
			if (valorTag.first == searchString) {
				return valorTag.second;
			}
		}
		else if (x.fills[i].first == "nd")
		{
			for (int j = 0; j < x.fills[i].second.size(); j++)
			{
				if (x.fills[i].second[j].first == "ref")
				{
					return referencia;
				}
			}
		}
	}
	return "0";
}

Coordinate MapaSolucio::extractCoordinates(XmlElement& x)
{
	//Trobar coords

	Coordinate coords;
	for (int i = 0; i < x.atributs.size(); i++)
	{
		if (x.atributs[i].first == "lat")
		{
			coords.lat = std::stod(x.atributs[i].second);
		}
		else if (x.atributs[i].first == "lon")
		{
			coords.lon = std::stod(x.atributs[i].second);
		}
	}

	return coords;
}