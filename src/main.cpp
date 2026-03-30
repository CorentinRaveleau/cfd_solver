#include "Mesh2D.hpp"
#include "ScalarField2D.hpp"
#include "VectorField2D.hpp"
#include <string>
#include <iostream>
#include <stdexcept>

int run(){
    // Mesh and geometry definition
    double const Lx = 1.0;
    double const Ly = 1.0;
    int const Nx = 11;
    int const Ny = 11;

    Mesh2D mesh(Lx, Ly, Nx, Ny);
    mesh.print_info();

    // Boundary Conditions
    double U_top = 1.0;

    // Definition of a velocity field (2D vector field)
    VectorDoubleField2D velocity("velocity", mesh,0.0,0.0);

    // Apply the lid driven boundary condition
    velocity.apply_lid_driven_bc(U_top);

    // Printing for testing
    std::cout << "Bottom wall: u = " << velocity.get_u(0,3) << ", v = "<< velocity.get_v(0,3) << std::endl;
    std::cout << "Left wall: u = " << velocity.get_u(5,0) << ", v = "<< velocity.get_v(5,0) << std::endl;
    std::cout << "Right wall: u = " << velocity.get_u(5,10) << ", v = "<< velocity.get_v(5,10) << std::endl;
    std::cout << "Top wall: u = " << velocity.get_u(10,5) << ", v = "<< velocity.get_v(10,5) << std::endl;
    return 0;
}

int main(){

    // Try to run the calculations, exit and print message if encountering errors
    try {
        return run();
    } catch(const std::exception& e) {
        std::cerr << "Encountered error: " << e.what() << std::endl;
    }
}
