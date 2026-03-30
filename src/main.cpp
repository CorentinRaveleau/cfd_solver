#include "../headers/Mesh2D.hpp"
#include "../headers/ScalarField2D.hpp"
#include <string>
#include <iostream>
#include <stdexcept>

int run(){
    double const Lx = 1.0;
    double const Ly = 1.0;
    int const Nx = 10;
    int const Ny = 10;

    Mesh2D mesh(Lx, Ly, Nx, Ny);

    mesh.print_info();

    ScalarDoubleField2D u("velocity", mesh, 1.0);

    std::cout << u.get_value(2,3);
    return 0;
}



int main(){
    try {
        return run();
    } catch(const std::exception& e) {
        std::cerr << "Mesh creation error: " << e.what() << std::endl;
    }
}
