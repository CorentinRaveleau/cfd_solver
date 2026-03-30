#include "ScalarField2D.hpp"
#include "VectorField2D.hpp"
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

ScalarDoubleField2D ScalarDoubleField2D::compute_laplacian() const{
    ScalarDoubleField2D laplacian("Laplacian_"+name, mesh, 0.0);
    for (int i=1; i<mesh.get_Ny()-1; i++){
        for (int j=1; j<mesh.get_Nx()-1; j++){
            laplacian.set_value(i,j,(get_value(i+1,j)-2*get_value(i,j)+get_value(i-1,j))/std::pow(mesh.get_dy(),2)
                                    + (get_value(i,j+1)-2*get_value(i,j)+get_value(i,j-1))/std::pow(mesh.get_dx(),2));
        }
    }
    return laplacian;
}

VectorDoubleField2D ScalarDoubleField2D::compute_gradient() const{
    VectorDoubleField2D gradient("gradient", mesh);
    for (int i=1; i<mesh.get_Ny()-1; i++){
        for (int j=1; j<mesh.get_Nx()-1; j++){
            gradient.set_u(i,j, (get_value(i,j+1)-get_value(i,j-1))/mesh.get_dx());
            gradient.set_v(i,j, (get_value(i+1,j)-get_value(i-1,j))/mesh.get_dy());
        }
    }
    return gradient;
}