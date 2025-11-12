//
//****************************************************************************************************
//                                 Cabeçalho da classe CARRO:
//****************************************************************************************************
//

#ifndef CARRO_H
#define CARRO_H

#include "veiculo.hpp"

class Carro : public Veiculo{

    public:
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Carro(double valor, string modelo, int ano, string cor, int chave_primaria);
        ~Carro();

        //---------------------------------------
        // Métodos especiais:
        //---------------------------------------

        string getTipo() override; //Método polimorfo para retornar tipo.
}; //Classe com herança de veiculo para carro.

#endif // CARRO_H