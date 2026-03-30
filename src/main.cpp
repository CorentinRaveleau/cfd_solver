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

void solve_poisson(ScalarDoubleField2D & pressure, VectorDoubleField2D const & velocity,
                    Mesh2D const & mesh, double dt, int n_iterations, bool print) {

    double dx2 = pow(mesh.get_dx(),2);
    double dy2 = pow(mesh.get_dy(),2);
    ScalarDoubleField2D rhs = velocity.compute_divergence();

    for (int iter = 0; iter < n_iterations; ++iter) {
        // Pressure boundary conditions

        // Anchor Point
        pressure.set_value(0,0, 0.0);

        // 0 pressure gradient in the direction normal to each wall
        for (int i = 0; i < mesh.get_Ny(); ++i) {
            // Left Wall
            pressure.set_value(i, 0, pressure.get_value(i,1));
            // Right Wall
            pressure.set_value(i, mesh.get_Nx()-1, pressure.get_value(i, mesh.get_Nx()-2));
        }
        for (int j = 0; j < mesh.get_Nx(); ++j) {
            // Top wall
            pressure.set_value(0, j, pressure.get_value(1,j));
            // Bot wall
            pressure.set_value(mesh.get_Ny()-1,j, pressure.get_value(mesh.get_Ny()-2,j));
        }
        
        // Update the pressure field from the divergence of the predicted velocity and laplacian operator
        for (int i = 1; i < mesh.get_Ny() - 1; ++i) {
            for (int j = 1; j < mesh.get_Nx() - 1; ++j) {
                pressure.set_value(i,j, (-(pressure.get_value(i,j+1)+pressure.get_value(i,j-1))/dx2
                                        -(pressure.get_value(i+1,j)+pressure.get_value(i-1,j))/dy2
                                        + dt*rhs.get_value(i,j))*dx2*dy2*2*(dx2+dy2));
            }
        }
    }
    if (print){
        std::cout << "Poisson solve completed (" << n_iterations << " iterations)" << std::endl;
    }
}

void project_velocity(VectorDoubleField2D& velocity, VectorDoubleField2D& velocity_new, ScalarDoubleField2D const & pressure, Mesh2D const & mesh, double dt, double rho){
        VectorDoubleField2D pressure_grad = pressure.compute_gradient();

        for (int i = 1; i < mesh.get_Ny() - 1; ++i) {
            for (int j = 1; j < mesh.get_Nx() - 1; ++j) {
                velocity.set_u(i,j, velocity_new.get_u(i,j)-dt*pressure_grad.get_u(i,j)/rho);
                velocity.set_v(i,j, velocity_new.get_v(i,j)-dt*pressure_grad.get_v(i,j)/rho);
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
    double const rho = 1;

    // Solver properties
    double dt = 1E-3;
    int poisson_iterations = 100;
    int time_steps = 200;

    // Display properties
    int print_freq = 10;

    // Boundary Conditions
    double const U_top = 1.0;

    // Definition of a velocity field (2D vector field)
    VectorDoubleField2D velocity("velocity", mesh, 0.0, 0.0);
    VectorDoubleField2D velocity_new("velocity_new", mesh, 0.0, 0.0);
    ScalarDoubleField2D pressure("pressure", mesh, 0.0);

    // Apply the lid driven boundary condition
    velocity.apply_lid_driven_bc(U_top);

    for (int step=0; step<time_steps; step++){

        if (step%print_freq == 0){
            std::cout << "Step " << step << "/" << time_steps << std::endl;
        }

        // Advance diffusion over a time step
        advance_diffusion(velocity, velocity_new, mesh, nu, dt);

        if (step%print_freq == 0){
            std::cout << "Divergence at point (9,5) before projection : " << velocity_new.compute_divergence(9,5) << std::endl;
        }

        // Solve the Poisson equation to find the Pressure field
        solve_poisson(pressure, velocity_new, mesh,dt, poisson_iterations, step%print_freq ==0);

        // Project the predicted velocity field onto divergence free velocity fields space using the calculated pressure gradient
        project_velocity(velocity, velocity_new, pressure, mesh, dt, rho);

        if (step%print_freq == 0){
            std::cout << "Divergence at point (9,5) before projection : " << velocity.compute_divergence(9,5) << std::endl;
        }

        velocity.apply_lid_driven_bc(U_top);
    }
    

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
