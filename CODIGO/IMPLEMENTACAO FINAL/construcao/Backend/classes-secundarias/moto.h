//
//****************************************************************************************************
//                                 Cabeçalho da classe CARRO:
//****************************************************************************************************
//

#ifndef MOTO_H
#define MOTO_H

#include "veiculo.h"
#include <QString>

class Moto : public Veiculo{

public:
    //---------------------------------------
    // Construtor e destrutor:
    //---------------------------------------

    Moto(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial);
    ~Moto();

    //---------------------------------------
    // Métodos especiais:
    //---------------------------------------

    QString getTipo() override; //Método polimorfo para retornar tipo.
}; //Classe com herança de veiculo para Moto.

#endif // MOTO_H
