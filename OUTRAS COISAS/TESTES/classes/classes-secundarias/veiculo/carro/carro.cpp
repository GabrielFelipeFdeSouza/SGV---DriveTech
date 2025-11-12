#include "carro.hpp"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe CARRO:
//****************************************************************************************************
//

Carro::Carro::Carro(double valor, string modelo, int ano, string cor, int chave_primaria) : Veiculo(valor, modelo, ano, cor, chave_primaria){
    //Sem implementação, apenas chamada do construtor de veiculo
}

Carro::~Carro(){

}

string getTipo(){
    return "Carro";
}