#include "../headers/Mesh2D.hpp"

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

int Mesh2D::get_index(int i, int j){
    return i*Nx + j;
}