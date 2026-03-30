#include "ScalarField2D.hpp"
#include "Mesh2D.hpp"

// Constructor
ScalarDoubleField2D::ScalarDoubleField2D(std::string name_, const Mesh2D & mesh_, double initial_value_) : name(name_), data(mesh_.get_Nnodes(), initial_value_), mesh(mesh_){

}

// Getter Function
double ScalarDoubleField2D::get_value(int i, int j) const{
    return data[mesh.get_index(i,j)];
}

void ScalarDoubleField2D::set_value(int i, int j, double value){
    data[mesh.get_index(i,j)] = value;
}

std::string ScalarDoubleField2D::get_name() const{
    return name;
}