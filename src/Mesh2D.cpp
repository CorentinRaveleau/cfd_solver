#include "../headers/Mesh2D.hpp"
#include <iostream>

Mesh2D::Mesh2D(double Lx_, double Ly_, int Nx_, int Ny_){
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

int Mesh2D::get_index(int i, int j) const {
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