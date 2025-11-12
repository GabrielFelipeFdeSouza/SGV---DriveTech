#include "moto.hpp"

//
//****************************************************************************************************
//                             Implementação dos métodos da classe MOTO:
//****************************************************************************************************
//

Moto::Moto::Moto(double valor, string modelo, int ano, string cor, int chave_primaria) : Veiculo(valor, modelo, ano, cor, chave_primaria){
    //Sem implementação, apenas chamada do construtor de veiculo
}

Moto::~Moto(){

}

string getTipo(){
    return "Moto";
}