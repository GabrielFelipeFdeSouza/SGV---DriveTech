//
//****************************************************************************************************
//                                 Cabeçalho da classe CARRO:
//****************************************************************************************************
//

#ifndef CARRO_H
#define CARRO_H

#include "veiculo.h"
#include <QString>

class Carro : public Veiculo{

public:
    //---------------------------------------
    // Construtor e destrutor:
    //---------------------------------------

    Carro(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial);
    ~Carro();

    //---------------------------------------
    // Métodos especiais:
    //---------------------------------------

    QString getTipo() override; //Método polimorfo para retornar tipo.
}; //Classe com herança de veiculo para carro.

#endif // CARRO_H
