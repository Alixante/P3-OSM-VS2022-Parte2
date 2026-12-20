// NEW PART 2
#include "pch.h"
#include "BallTree.h"



void BallTree::construirArbre(const std::vector<Coordinate>& coordenades) {

    // TODO: Utilitza aquest metode per construir el teu BallTree
    // TODO: amb les coordenades que se us passen per parametre

    if (coordenades.size() != 0)
    {
        recContruccioArbre(coordenades);
    }
}

/*
function construct_balltree is
    input: D, an array of data points.
    output: B, the root of a constructed ball tree.

    if a single point remains then
        create a leaf B containing the single point in D
        return B
    else
        let c be the dimension of greatest spread
        let p be the central point selected considering c
        let L, R be the sets of points lying to the left and right of the median along dimension c
        create B with two children: 
            B.pivot := p
            B.child1 := construct_balltree(L),
            B.child2 := construct_balltree(R),
            let B.radius be maximum distance from p among children
        return B
    end if
end function
*/

BallTree* BallTree::recContruccioArbre(const std::vector<Coordinate>& coordenades)
{
    m_coordenades = coordenades;
    if (coordenades.size() == 1)
    {
        m_pivot = coordenades[0];
        m_radi = 0;
        m_right = nullptr;
        m_left = nullptr;
        return this;
    }
    else
    {
        Coordinate C = calculatePivot(coordenades);
        Coordinate A = findFurthestCoord(C, coordenades);
        Coordinate B = findFurthestCoord(A, coordenades);

        m_pivot = C;
        m_radi = Util::DistanciaHaversine(C, A);
        std::vector<Coordinate> esq, dret;
        for (int i = 0; i < coordenades.size(); i++)
        {
            if (Util::DistanciaHaversine(coordenades[i], A) < Util::DistanciaHaversine(coordenades[i], B))
            {
                esq.push_back(coordenades[i]);
            }
            else 
            {
                dret.push_back(coordenades[i]);
            }
        }
        m_left = new BallTree;  
        m_left->setArrel(this);
        m_left->recContruccioArbre(esq);

        m_right = new BallTree;
        m_right->setArrel(this);
        m_right->recContruccioArbre(dret);
        
        return this;
    }
}

Coordinate BallTree::calculatePivot(const std::vector<Coordinate>& coords) {

    if (coords.size() == 1)
    {
        return coords[0];
    }
    double x = 0.0f, y = 0.0f, z = 0.0f;
    for (Coordinate point : coords) {
        x += cos(Util::deg2Rad(point.lat)) * cos(Util::deg2Rad(point.lon));
        y += cos(Util::deg2Rad(point.lat)) * sin(Util::deg2Rad(point.lon));
        z += sin(Util::deg2Rad(point.lon));
    }

    x = x / coords.size();
    y = y / coords.size();
    z = z / coords.size();

    double lat = Util::rad2Deg(atan2(y, z));
    double lon = Util::rad2Deg(atan2(z, sqrt(x * x + y * y)));

    return Coordinate{ lat, lon };
}

Coordinate BallTree::findFurthestCoord(const Coordinate c, const std::vector<Coordinate>& coords)
{
    Coordinate A = coords[0];
    double maxDistance = Util::DistanciaHaversine(A, c);
    for (int i = 0; i < coords.size(); i++)
    {
        double dist = Util::DistanciaHaversine(coords[i], c);
        if (dist > maxDistance)
        {
            A = coords[i];
            maxDistance = dist;
        }
    }
    return A;
}



void BallTree::inOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
}
void BallTree::preOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
}

void BallTree::postOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
}

Coordinate BallTree::nodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball) {
    // TODO: TASCA 3
    return Q; // Fake!
}



