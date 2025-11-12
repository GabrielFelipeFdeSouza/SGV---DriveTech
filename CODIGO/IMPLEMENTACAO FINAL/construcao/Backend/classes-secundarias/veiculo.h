//
//****************************************************************************************************
//                                 Cabeçalho da classe VEICULO:
//****************************************************************************************************
//

#ifndef VEICULO_H
#define VEICULO_H

#include <QString>

class Veiculo{

private:
    //---------------------------------------
    // Atributos do veiculo (Dados):
    //---------------------------------------
    double valor;
    QString modelo;
    int ano;
    QString cor;
    int chave_primaria;
    bool status_disponibilidade;
    QString filial;

public:
    //---------------------------------------
    // Construtor e destrutor:
    //---------------------------------------

    Veiculo(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial);
    ~Veiculo();

    //---------------------------------------
    // Geters e seters:
    //---------------------------------------

    double getValor();
    QString getModelo();
    int getAno();
    QString getCor();
    int getChavePrimaria();
    bool getStatusDisponibilidade();
    QString getFilial();

    void setValor(double valor);
    void setModelo(QString modelo);
    void setAno(int ano);
    void setCor(QString cor);
    void setChavePrimaria(int chave_primaria);
    void setStatusDisponibilidade(bool status_disponibilidade);
    void setFilial(QString filial);

    //---------------------------------------
    // Métodos especiais:
    //---------------------------------------

    virtual QString getTipo()=0; //Método polimorfo para obter o tipo de veículo (carro, moto)
};

#endif // VEICULO_H
