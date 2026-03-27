#include "../headers/ScalarField2D.hpp"
#include "../headers/Mesh2D.hpp"

ScalarDoubleField2D::ScalarDoubleField2D(std::string name_, const Mesh2D & mesh_) : name(name_), mesh(mesh_){
    data.resize(mesh.get_Nnodes());
    for (int i = 0; i<mesh.get_Nnodes(); i++){
        data[i] = 0;
    }
}

ScalarDoubleField2D::ScalarDoubleField2D(std::string name_, const Mesh2D & mesh_, double initial_value_) : name(name_), mesh(mesh_){
    data.resize(mesh.get_Nnodes());
    for (int i = 0; i<mesh.get_Nnodes(); i++){
        data[i] = initial_value_;
    }
}

double ScalarDoubleField2D::get_value(int i, int j) const{ 
    return data[mesh.get_index(i,j)];
}