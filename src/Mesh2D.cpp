#include "Mesh2D.hpp"
#include <iostream>
#include <stdexcept>

Mesh2D::Mesh2D(double Lx_, double Ly_, int Nx_, int Ny_){

    // Check invalid arguments
    if (Nx_ < 2){
        throw std::invalid_argument("Nx must be >= 2.");
    }
    if (Ny_<2){
        throw std::invalid_argument("Ny must be >= 2.");
    }
    if (Lx_<=0){
        throw std::invalid_argument("Lx must be > 0 ");
    }
    if (Ly_<=0){
        throw std::invalid_argument("Ly must be > 0 ");
    }

    Lx = Lx_;
    Ly = Ly_;
    Nx = Nx_;
    Ny = Ny_;
    dx = Lx/(Nx-1);
    dy = Ly/(Ny-1);
    x.resize(Nx*Ny);
    y.resize(Nx*Ny);

    for (int i=0; i<Nx; i++){
        for (int j=0; j<Ny; j++){
            x[get_index(i,j)] = i*dx;
            y[get_index(i,j)] = j*dy;
        }
    }
}

// Getter functions
int Mesh2D::get_index(int i, int j) const {
    // Check for out of range indices
    if (i<0 || i >= Nx){
        throw std::out_of_range("i index out of range, value: " + std::to_string(i));
    }
    if (j<0 || j >= Ny){
        throw std::out_of_range("j index out of range, value :"+std::to_string(j));
    }
    return i*Ny + j;
}

int Mesh2D::get_Nx() const {
    return Nx;
}

int Mesh2D::get_Ny() const {
    return Ny;
}

int Mesh2D::get_Nnodes() const {
    return Nx*Ny;
}

double Mesh2D::get_dx() const {
    return dx;
}

double Mesh2D::get_dy() const {
    return dy;
}

void Mesh2D::print_info() const {
    std::cout << "##########################################"<< std::endl;
    std::cout << "#########  Mesh Informations    ##########"<< std::endl;
    std::cout << "##########################################"<< std::endl;
    std::cout << std::endl;
    std::cout << "Domain size = " << Lx << "x" << Ly << std::endl;
    std::cout << "Mesh size = " << dx << "x" << dy << std::endl;
    std::cout << "Number of nodes = " << Nx*Ny << std::endl;
    std::cout << "Number of elements = " << (Nx-1)*(Ny-1) << std::endl;
}