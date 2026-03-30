#pragma once
#include <vector>

class Mesh2D{
    // 2D Mesh object defined as a 2 1D array of coordinates

    double Lx;              // Length of the domain in direction x
    double Ly;              // Length of the domain in direction y

    int Nx;                 // Number of nodes in direction x
    int Ny;                 // Number of nodes in direction y

    double dx;              // Mesh size in direction x
    double dy;              // Mesh size in direction y

    std::vector<double> x;  // 1D array of the x coordinates of the nodes
    std::vector<double> y;  // 1D array of the y coordinates of the nodes

    public:
        // Constructor
        Mesh2D(double Lx_, double Ly_, int Nx_, int Ny_);

        // Getter functions
        int get_index(int i, int j) const;
        int get_Nx() const;
        int get_Ny() const;
        int get_Nnodes() const;
        double get_dx() const;
        double get_dy() const;

        void print_info() const;
};