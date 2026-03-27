#include "../headers/Mesh2D.hpp"


int main(){

    double const Lx = 1.0;
    double const Ly = 1.0;
    int const Nx = 10;
    int const Ny = 10;

    Mesh2D mesh(Lx, Ly, Nx, Ny);
    mesh.print_info();

}