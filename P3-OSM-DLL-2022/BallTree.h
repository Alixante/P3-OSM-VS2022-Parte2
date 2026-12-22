// NEW PART 2
#pragma once
#include "pch.h"

#include "Util.h"
#include <list>
#include <algorithm>

class BallTree {

public:
    BallTree() {
        m_left = nullptr;
        m_right = nullptr;
        m_radi = 0.001;
        m_pivot = Coordinate { 0.0, 0.0 };
        m_root = nullptr;
    }

    // Getters
    BallTree* getArrel() {
        return m_root;
    }

    Coordinate getPivot() {
        return m_pivot;
    }

    double getRadi() {
        return m_radi;
    }

    BallTree* getDreta() {
        return m_right;
    }

    BallTree* getEsquerre() {
        return m_left;
    }

    std::vector<Coordinate>& getCoordenades() {
        return m_coordenades;
    }

    // Setters
    void setArrel(BallTree* root) {
        m_root = root;
    }

    void setPivot(Coordinate pivot) {
        m_pivot = pivot;
    }

    void setRadius(double radi) {
        m_radi = radi;
    }

    void setDreta(BallTree* right) {
        m_right = right;
    }

    void setEsquerre(BallTree* left) {
        m_left = left;
    }

    void setCoordenades(std::vector<Coordinate>& coordenades) {
        m_coordenades = coordenades;
    }



    BallTree* recContruccioArbre(const std::vector<Coordinate>& coordenades);
    Coordinate findFurthestCoord(const Coordinate c, const std::vector<Coordinate>& coords);

    // Metodes a implementar
    void construirArbre(const std::vector<Coordinate>& coordenades);
    void inOrdre(std::vector<std::list<Coordinate>>& out);
    void preOrdre(std::vector<std::list<Coordinate>>& out);
    void postOrdre(std::vector<std::list<Coordinate>>& out);
    Coordinate nodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball);
    Coordinate recNodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball);

    Coordinate nodeMesProper2(Coordinate targetQuery, Coordinate& Q, BallTree* ball);


    // Destructor
    ~BallTree() = default;


    //Auxiliar
    bool vectorConteCoords(const std::vector<Coordinate>& coords, const Coordinate& c);
    bool esFulla() { return (m_left == nullptr && m_right == nullptr); } // Potser afegir  && m_root != nullptr, pero no van els tests amb allo
    Coordinate trobarProper(const std::vector<Coordinate>& coords, const Coordinate& c);



private:
    BallTree* m_root;
    BallTree* m_left;
    BallTree* m_right;
    double m_radi;
    Coordinate m_pivot;
    std::vector<Coordinate> m_coordenades;

};

