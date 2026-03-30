#pragma once
#include "Mesh2D.hpp"
#include "ScalarField2D.hpp"
#include <string>
#include <vector>

class VectorDoubleField2D{
    // 2D field of a double vector

    std::string name;               // Field Name
    ScalarDoubleField2D u;          // First 2D scalar field component
    ScalarDoubleField2D v;          // Second 2D scalar field component

    Mesh2D const & mesh;            // Mesh over which the field is defined

    public:
        // Constructor
        VectorDoubleField2D(std::string name_, Mesh2D const & mesh_, double u0=0.0, double v0=0.0);
        VectorDoubleField2D(const VectorDoubleField2D&) = default;

        // Operator
        VectorDoubleField2D& operator=(const VectorDoubleField2D& other);

        // Getter functions
        double get_u(int i, int j) const;
        double get_v(int i, int j) const;
        void set_u(int i, int j, double value);
        void set_v(int i, int j, double value);
        Mesh2D const & get_mesh() const;
        void apply_lid_driven_bc(double U_lid);
        ScalarDoubleField2D compute_laplacian_u() const;
        ScalarDoubleField2D compute_laplacian_v() const;
        ScalarDoubleField2D compute_divergence() const;
        double compute_divergence(int i, int j) const;
};