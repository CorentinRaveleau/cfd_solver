#include "Mesh2D.hpp"
#include "ScalarField2D.hpp"
#include "VectorField2D.hpp"
#include <string>
#include <iostream>
#include <stdexcept>

int run(){
    double const Lx = 1.0;
    double const Ly = 1.0;
    int const Nx = 11;
    int const Ny = 11;

    Mesh2D mesh(Lx, Ly, Nx, Ny);

    mesh.print_info();

    VectorDoubleField2D velocity("velocity", mesh,1.0,0.0);

    velocity.set_u(2,3, 5.0);
    velocity.set_v(4,1, 2.0);
    std::cout << "u = " << velocity.get_u(2,3) << ", v = "<< velocity.get_v(4,1) << std::endl;
    return 0;
}

int main(){
    try {
        return run();
    } catch(const std::exception& e) {
        std::cerr << "Mesh creation error: " << e.what() << std::endl;
    }
}
