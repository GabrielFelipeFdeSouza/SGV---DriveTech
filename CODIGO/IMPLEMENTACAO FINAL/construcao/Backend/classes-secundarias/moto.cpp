#include "moto.h"

//
//****************************************************************************************************
//                             Implementação dos métodos da classe MOTO:
//****************************************************************************************************
//

Moto::Moto::Moto(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial) : Veiculo(valor, modelo, ano, cor, chave_primaria, filial){
    //Sem implementação, apenas chamada do construtor de veiculo
}

Moto::~Moto(){

}

QString Moto::getTipo(){
    return "Moto";
}
