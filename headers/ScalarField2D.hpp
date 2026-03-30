#pragma once
#include "Mesh2D.hpp"
#include <string>
#include <vector>

class VectorDoubleField2D;

class ScalarDoubleField2D{
    // 2D field of a double

    std::string name;               // Field name
    std::vector<double> data;       // 1D vector storing the 2D data

    Mesh2D const & mesh;            // Mesh over which the field is defined

    public:
        // Constructor
        ScalarDoubleField2D(std::string name_, Mesh2D const & mesh_, double initial_value_ = 10.0);

        // Getter functions
        double get_value(int i, int j) const;
        void set_value(int i, int j, double value);
        std::string get_name() const;

        ScalarDoubleField2D compute_laplacian() const;
        VectorDoubleField2D compute_gradient() const;
};