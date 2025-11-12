#include "veiculo.h"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VEICULO:
//****************************************************************************************************
//

Veiculo::Veiculo(double valor, QString modelo, int ano, QString cor, int chave_primaria, QString filial){
    setValor(valor);
    setModelo(modelo);
    setAno(ano);
    setCor(cor);
    setChavePrimaria(chave_primaria);
    setFilial(filial);
}

Veiculo::~Veiculo(){

}

double Veiculo::getValor(){
    return this->valor;
}

QString Veiculo::getModelo(){
    return this->modelo;
}

int Veiculo::getAno(){
    return this->ano;
}

QString Veiculo::getCor(){
    return this->cor;
}

int Veiculo::getChavePrimaria(){
    return this->chave_primaria;
}

bool Veiculo::getStatusDisponibilidade(){
    return this->status_disponibilidade;
}

QString Veiculo::getFilial(){
    return this->filial;
}

void Veiculo::setValor(double valor){
    this->valor = valor;
}

void Veiculo::setModelo(QString modelo){
    this->modelo = modelo;
}

void Veiculo::setAno(int ano){
    this->ano = ano;
}

void Veiculo::setCor(QString cor){
    this->cor = cor;
}

void Veiculo::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}

void Veiculo::setStatusDisponibilidade(bool status_disponibilidade){
    this->status_disponibilidade = status_disponibilidade;
}

void Veiculo::setFilial(QString filial){
    this->filial = filial;
}
