#include "carro.h"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe CARRO:
//****************************************************************************************************
//

Carro::Carro::Carro(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial) : Veiculo(valor, modelo, ano, cor, chave_primaria, filial){
    //Sem implementação, apenas chamada do construtor de veiculo
}

Carro::~Carro(){

}

QString Carro::getTipo(){
    return "Carro";
}
