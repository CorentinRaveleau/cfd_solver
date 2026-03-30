#include "VectorField2D.hpp"
#include "ScalarField2D.hpp"
#include "Mesh2D.hpp"

// Constructor
VectorDoubleField2D::VectorDoubleField2D(std::string name_, const Mesh2D & mesh_, double u0, double v0) : name(name_), u(name+"_u",mesh_, u0), v(name+"_v",mesh_, v0), mesh(mesh_){

}

// Operator
VectorDoubleField2D& VectorDoubleField2D::operator=( VectorDoubleField2D const & other){
    // Copy u and v data
    for (int i = 0; i < mesh.get_Ny(); ++i) {
        for (int j = 0; j < mesh.get_Nx(); ++j) {
            u.set_value(i, j, other.get_u(i, j));
            v.set_value(i, j, other.get_v(i, j));
        }
    }
    return *this;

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

void VectorDoubleField2D::apply_lid_driven_bc(double U_lid){
    // No-slip Bottom Wall
    for (int j=0;j<mesh.get_Nx(); j++){
        set_u(0,j,0.0);
        set_v(0,j,0.0);
    }
    // No-slip Left Wall
    for (int i=0;i<mesh.get_Ny(); i++){
        set_u(i,0,0.0);
        set_v(i,0,0.0);
    }
    // No-slip Right Wall
    for (int i=0;i<mesh.get_Ny(); i++){
        set_u(i,mesh.get_Nx()-1,0.0);
        set_v(i,mesh.get_Nx()-1,0.0);
    }
    // Imposed U Top Wall
    for (int j=0;j<mesh.get_Nx(); j++){
        set_u(mesh.get_Ny()-1,j,U_lid);
        set_v(mesh.get_Ny()-1,j,0.0);
    }
}
        
ScalarDoubleField2D VectorDoubleField2D::compute_laplacian_u() const{
    ScalarDoubleField2D laplacian_u("Laplacian_"+u.get_name(), mesh, 0.0);
    for (int i=1; i<mesh.get_Ny()-1; i++){
        for (int j=1; j<mesh.get_Nx()-1; j++){
            laplacian_u.set_value(i,j,(u.get_value(i+1,j)-2*u.get_value(i,j)+u.get_value(i-1,j))/std::pow(mesh.get_dy(),2)
                                    + (u.get_value(i,j+1)-2*u.get_value(i,j)+u.get_value(i,j-1))/std::pow(mesh.get_dx(),2));
        }
    }
    return laplacian_u;
}

ScalarDoubleField2D VectorDoubleField2D::compute_laplacian_v() const{
    ScalarDoubleField2D laplacian_v("Laplacian_"+v.get_name(), mesh, 0.0);
    for (int i=1; i<mesh.get_Ny()-1; i++){
        for (int j=1; j<mesh.get_Nx()-1; j++){
            laplacian_v.set_value(i,j,(v.get_value(i+1,j)-2*v.get_value(i,j)+v.get_value(i-1,j))/std::pow(mesh.get_dy(),2)
                                    + (v.get_value(i,j+1)-2*v.get_value(i,j)+v.get_value(i,j-1))/std::pow(mesh.get_dx(),2));
        }
    }
    return laplacian_v;
}