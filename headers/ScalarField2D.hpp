#pragma once
#include "Mesh2D.hpp"
#include <string>
#include <vector>

class ScalarDoubleField2D{

    std::string name;
    std::vector<double> data;

    Mesh2D const & mesh;

    public:
        ScalarDoubleField2D(std::string name_, Mesh2D const & mesh_);
        ScalarDoubleField2D(std::string name_, Mesh2D const & mesh_, double initial_value_);
        double get_value(int i, int j) const;
        void set_value(int i, int j, double value);
};