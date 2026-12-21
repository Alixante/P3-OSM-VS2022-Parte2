// NEW PART 2
#include "pch.h"
#include "BallTree.h"

//Left -> ROot -> Right
void BallTree::inOrdre(std::vector<std::list<Coordinate>>& out) {
    if (m_left != nullptr)
    {
        m_left->inOrdre(out);
    }
    if (m_coordenades.size() != 0)
    {
        out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
    }
    if (m_right != nullptr)
    {
        m_right->inOrdre(out);
    }
}


//Root -> Left _> Right
void BallTree::preOrdre(std::vector<std::list<Coordinate>>& out) {
    if (m_coordenades.size() != 0)
    {
        out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
    }
    if (m_left != nullptr)
    {
        m_left->preOrdre(out);
    }
    if (m_right != nullptr)
    {
        m_right->preOrdre(out);
    }
}

//Left->Right->Root
void BallTree::postOrdre(std::vector<std::list<Coordinate>>& out) {
    if (m_left != nullptr)
    {
        m_left->postOrdre(out);
    }
    if (m_right != nullptr)
    {
        m_right->postOrdre(out);
    }
    if (m_coordenades.size() != 0)
    {
        out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
    }
}

Coordinate BallTree::nodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball) {
    // TODO: TASCA 3

    BallTree* inici = ball;
    if (ball == nullptr) 
    {
        inici = this;
    }
    return recNodeMesProper(targetQuery, Q, inici);
}

Coordinate BallTree::recNodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball)
{
    if (ball == nullptr) {
        return Q;
    }
    double D1 = Util::DistanciaHaversine(ball->m_pivot, targetQuery);
    double D2 = Util::DistanciaHaversine(targetQuery, Q);

    if (D1 - ball->getRadi() >= D2)
    {
        return Q;
    }
    if (ball->getEsquerre() == nullptr && ball->getDreta() == nullptr) //ball->esFulla()
    {
        if (!ball->m_coordenades.empty()) {
            //Q = trobarProper(ball->m_coordenades, targetQuery); //CONTINUAR POR AQUI______________________________________________
            Coordinate aux = trobarProper(ball->m_coordenades, targetQuery);
            double distCandidat = Util::DistanciaHaversine(targetQuery, aux);
            if ((Q.lat == 0.0000000 && Q.lon == 0.0000000) || (distCandidat < D2))
            {
                Q = aux;
            }
        }
        return Q;
    }
    else
    {
        if (ball->m_left != nullptr && ball->m_right != nullptr)
        {
            double Da = Util::DistanciaHaversine(targetQuery, ball->m_left->m_pivot);
            double Db = Util::DistanciaHaversine(targetQuery, ball->m_right->m_pivot);
            if (Da < Db)
            {
                nodeMesProper(targetQuery, Q, ball->m_left);
                nodeMesProper(targetQuery, Q, ball->m_right);

            }
            else
            {
                nodeMesProper(targetQuery, Q, ball->m_right);
                nodeMesProper(targetQuery, Q, ball->m_left);
            }
        }
        else if (ball->m_left != nullptr)
        {
            nodeMesProper(targetQuery, Q, ball->m_left);
        }
        else if (ball->m_right != nullptr)
        {
            nodeMesProper(targetQuery, Q, ball->m_right);
        }
        return Q;
    }
}


//Backup de nodeMesProper
Coordinate BallTree::nodeMesProper2(Coordinate targetQuery, Coordinate& Q, BallTree* ball)
{
    if (ball == nullptr) {
        return Q;
    }
    double D1 = Util::DistanciaHaversine(ball->m_pivot, targetQuery);
    double D2 = Util::DistanciaHaversine(targetQuery, Q);

    if (D1 - ball->getRadi() >= D2)
    {
        return Q;
    }
    if (ball->getEsquerre() == nullptr && ball->getDreta() == nullptr) //ball->esFulla()
    {
        if (!ball->m_coordenades.empty()) {
            //Q = trobarProper(ball->m_coordenades, targetQuery); //CONTINUAR POR AQUI______________________________________________
            Coordinate aux = trobarProper(ball->m_coordenades, targetQuery);
            double distCandidat = Util::DistanciaHaversine(targetQuery, aux);
            if ((Q.lat == 0.0000000 && Q.lon == 0.0000000) || (distCandidat < D2))
            {
                Q = aux;
            }
        }
        return Q;
    }
    else
    {
        if (ball->m_left != nullptr && ball->m_right != nullptr)
        {
            double Da = Util::DistanciaHaversine(targetQuery, ball->m_left->m_pivot);
            double Db = Util::DistanciaHaversine(targetQuery, ball->m_right->m_pivot);
            if (Da < Db)
            {
                ball->nodeMesProper(targetQuery, Q, ball->m_left);
                ball->nodeMesProper(targetQuery, Q, ball->m_right);

            }
            else
            {
                ball->nodeMesProper(targetQuery, Q, ball->m_right);
                ball->nodeMesProper(targetQuery, Q, ball->m_left);
            }
        }
        else if (ball->m_left != nullptr)
        {
            ball->nodeMesProper(targetQuery, Q, ball->m_left);
        }
        else if (ball->m_right != nullptr)
        {
            ball->nodeMesProper(targetQuery, Q, ball->m_right);
        }
        return Q;
    }
}


void BallTree::construirArbre(const std::vector<Coordinate>& coordenades) {

    // TODO: Utilitza aquest metode per construir el teu BallTree
    // TODO: amb les coordenades que se us passen per parametre


    //TODO ____________________
    //OPTIMIZAR ESTO CON ALGUN MAP O SET
    //___________________________


    std::vector<Coordinate> vists;
    std::vector<Coordinate> unics;

    for (int i = 0; i < coordenades.size(); i++)
    {
        vists.push_back(coordenades[i]);
        if (!vectorConteCoords(unics, coordenades[i]))
        {
            unics.push_back(coordenades[i]);
        }
    }


    if (unics.size() != 0)
    {
        recContruccioArbre(unics);
    }
}

bool BallTree::vectorConteCoords(const std::vector<Coordinate>& coords, const Coordinate& c)
{
    for (int i = 0; i < coords.size(); i++)
    {
        if (coords[i].lat == c.lat && coords[i].lon == c.lon)
        {
            return true;
        }
    }
    return false;
}

Coordinate BallTree::trobarProper(const std::vector<Coordinate>& coords, const Coordinate& c)
{
    if (coords.empty()) { return c; }
    Coordinate result = coords[0];
    double min = Util::DistanciaHaversine(coords[0], c);
    for (int i = 1; i < coords.size(); i++)
    {
        double dist = Util::DistanciaHaversine(coords[i], c);
        if (dist < min)
        {
            result = coords[i];
            min = dist;
        }
    }
    return result;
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
        Coordinate C = Util::calcularPuntCentral(m_coordenades);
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





