// NEW PART 2
#pragma once
#include "pch.h"
#include "Util.h"

#include "MapaBase.h"
#include <climits>
#include "PuntDeInteresBotigaSolucio.h"
#include "PuntDeInteresRestaurantSolucio.h"
#include "CamiSolucio.h"
#include <unordered_map>
#include <vector>

#include "GrafSolucio.h"
#include "BallTree.h"

// Pots esborrar tot aquest fitxer i utilitzar el teu si ho veus oportu.

class MapaSolucio : public MapaBase {

public:
    MapaSolucio() {

    }

    ~MapaSolucio() {

    }

    // Metodes a implementar de la primera part
    void getPdis(std::vector<PuntDeInteresBase*>&);
    void getCamins(std::vector<CamiBase*>&);
    void parsejaXmlElements(std::vector<XmlElement>& xmlElements);

    // Metode a implementar de la segona part
    CamiBase* buscaCamiMesCurt(PuntDeInteresBase* desde, PuntDeInteresBase* a);

private:

	//PART 2
	


	//FI PART 2


	void addAllNodesTovector(std::vector<CamiSolucio*> camins);


	// PART 1 ______________
	std::unordered_map<std::string, Coordinate> m_nodesVia;
	std::vector<Coordinate> m_nodesViaCoords;
	//std::unordered_map<std::string, CamiBase*> m_camins;
	std::vector<CamiSolucio*> m_camins;
	std::unordered_map<std::string, PuntDeInteresBase*> m_puntsInteres;


	bool isPdis(std::vector<XmlElement>::iterator it);

	void insertPdis(XmlElement& x); //COMPLETADO
	void insertCami(XmlElement& x); //EJERCICIO 1
	void insertNode(XmlElement& x); //EJERCICIO 2
	void processNodesIntoCamins(); //LO DEJAS PA LUEGO
	PuntDeInteresBotigaSolucio* constructBotiga(XmlElement& x);
	PuntDeInteresRestaurantSolucio* constructRestaurant(XmlElement& x);

	bool findValueAtribut(XmlElement& x, const std::string& searchString, std::string& outStr);
	//Per eficiencia, hi ha un findFills que si el troba l'escriu a outStr
	bool findValueFills(XmlElement& x, const std::string& searchString, const std::string& referencia = "");
	bool findValueFills(XmlElement& x, const std::string& searchString, std::string& outStr, const std::string& referencia = "");
	std::string extractValueAtribut(XmlElement& x, const std::string& searchString);
	std::string extractValueFills(XmlElement& x, const std::string& searchString, const std::string& referencia = "");
	Coordinate extractCoordinates(XmlElement& x);

	GrafSolucio* m_graf;
	BallTree* m_ballTree;

	//FI PART 1



	
};
