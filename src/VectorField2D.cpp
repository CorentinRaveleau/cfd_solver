#include "VectorField2D.hpp"
#include "ScalarField2D.hpp"
#include "Mesh2D.hpp"

// Constructor
VectorDoubleField2D::VectorDoubleField2D(std::string name_, const Mesh2D & mesh_, double u0, double v0) : name(name_), u(name+"_u",mesh_, u0), v(name+"_v",mesh_, v0), mesh(mesh_){

}

// Getter functions
double VectorDoubleField2D::get_u(int i, int j) const{
    return u.get_value(i,j);
}
double VectorDoubleField2D::get_v(int i, int j) const{
    return v.get_value(i,j);
}

void VectorDoubleField2D::set_u(int i, int j, double value){
    u.set_value(i,j,value);
}

void VectorDoubleField2D::set_v(int i, int j, double value){
    v.set_value(i,j,value);
}

Mesh2D const & VectorDoubleField2D::get_mesh() const{
    return mesh;
}