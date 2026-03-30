#include "Mesh2D.hpp"
#include "ScalarField2D.hpp"
#include "VectorField2D.hpp"
#include <string>
#include <iostream>
#include <stdexcept>

void advance_diffusion(VectorDoubleField2D const & velocity, VectorDoubleField2D & velocity_new, Mesh2D & mesh, double nu, double dt){
    ScalarDoubleField2D laplacian_u = velocity.compute_laplacian_u();
    ScalarDoubleField2D laplacian_v = velocity.compute_laplacian_v();

    for (int i=1; i<mesh.get_Ny()-1; i++){
        for (int j=1; j<mesh.get_Nx()-1; j++){
            velocity_new.set_u(i,j, velocity.get_u(i,j)+ nu*dt*laplacian_u.get_value(i,j));
            velocity_new.set_v(i,j, velocity.get_v(i,j)+ nu*dt*laplacian_v.get_value(i,j));
        }
    }
}

int run(){
    // Mesh and geometry definition
    double const Lx = 1.0;
    double const Ly = 1.0;
    int const Nx = 11;
    int const Ny = 11;

    Mesh2D mesh(Lx, Ly, Nx, Ny);
    mesh.print_info();

    // Fluid properties
    double const nu = 1E-3;

    // Solver properties;
    double dt = 1E-3;

    // Boundary Conditions
    double const U_top = 1.0;

    // Definition of a velocity field (2D vector field)
    VectorDoubleField2D velocity("velocity", mesh, 0.0, 0.0);
    VectorDoubleField2D velocity_new("velocity_new", mesh, 0.0, 0.0);

    // Apply the lid driven boundary condition
    velocity.apply_lid_driven_bc(U_top);

    // Advance diffusion over a time step
    advance_diffusion(velocity, velocity_new, mesh, nu, dt);

    velocity = velocity_new;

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
