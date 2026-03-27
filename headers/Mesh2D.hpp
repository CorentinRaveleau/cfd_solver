#pragma once
#include <vector>

class Mesh2D{
    double Lx;
    double Ly;

    int Nx;
    int Ny;

    double dx;
    double dy;

    std::vector<double> x;
    std::vector<double> y;

    public:
        Mesh2D(double Lx_, double Ly_, int Nx_, int Ny_);
        int get_index(int i, int j);
        int get_Nx();
        int get_Ny();
        int get_Nnodes();
        void print_info();
};