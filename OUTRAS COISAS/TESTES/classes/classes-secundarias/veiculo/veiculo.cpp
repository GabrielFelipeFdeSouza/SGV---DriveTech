#include "veiculo.hpp"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VEICULO:
//****************************************************************************************************
//

Veiculo::Veiculo(double valor, string modelo, int ano, string cor, int chave_primaria){
    setValor(valor);
    setModelo(modelo);
    setAno(ano);
    setCor(cor);
    setChavePrimaria(chave_primaria);
}

Veiculo::~Veiculo(){

}

double Veiculo::getValor(){
    return this->valor;
}

string Veiculo::getModelo(){
    return this->modelo;
}

int Veiculo::getAno(){
    return this->ano;
}

string Veiculo::getCor(){
    return this->cor;
}

int Veiculo::getChavePrimaria(){
    return this->chave_primaria;
}

string Veiculo::getStatusDisponibilidade(){
    return this->status_disponibilidade;
}

void Veiculo::setValor(double valor){
    this->valor = valor;
}

void Veiculo::setModelo(string modelo){
    this->modelo = modelo;
}

void Veiculo::setAno(int ano){
    this->ano = ano;
}

void Veiculo::setCor(string cor){
    this->cor = cor;
}

void Veiculo::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}

void Veiculo::setStatusDisponibilidade(string status_disponibilidade){
    this->status_disponibilidade = status_disponibilidade;
}