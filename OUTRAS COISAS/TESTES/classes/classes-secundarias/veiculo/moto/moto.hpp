//
//****************************************************************************************************
//                                 Cabeçalho da classe CARRO:
//****************************************************************************************************
//

#ifndef MOTO_H
#define MOTO_H

#include "veiculo.hpp"

class Moto : public Veiculo{

    public:
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Moto(double valor, string modelo, int ano, string cor, int chave_primaria);
        ~Moto();

        //---------------------------------------
        // Métodos especiais:
        //---------------------------------------

        string getTipo() override; //Método polimorfo para retornar tipo.
}; //Classe com herança de veiculo para Moto.

#endif // MOTO_H