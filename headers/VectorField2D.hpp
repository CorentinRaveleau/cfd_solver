#pragma once
#include "Mesh2D.hpp"
#include "ScalarField2D.hpp"
#include <string>
#include <vector>

class VectorDoubleField2D{

    std::string name;
    ScalarDoubleField2D u;
    ScalarDoubleField2D v;

    Mesh2D const & mesh;

    public:
        VectorDoubleField2D(std::string name_, Mesh2D const & mesh_, double u0=0.0, double v0=0.0);
        double get_u(int i, int j) const;
        double get_v(int i, int j) const;
        void set_u(int i, int j, double value);
        void set_v(int i, int j, double value);
        Mesh2D const & get_mesh() const;
};