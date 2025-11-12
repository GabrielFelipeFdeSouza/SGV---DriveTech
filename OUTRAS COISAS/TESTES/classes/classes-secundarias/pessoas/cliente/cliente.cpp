#include "cliente.hpp"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe CLIENTE:
//****************************************************************************************************
//

Cliente::Cliente(string nome, string cpf_ou_cnpj, int tipo, int qtd_compras, int chave_primaria){
    setNome(nome);
    setCpfOuCnpj(cpf_ou_cnpj);
    setTipo(tipo);
    setQtdCompras(qtd_compras);
    setChavePrimaria(chave_primaria);
}

Cliente::~Cliente(){

}

string Cliente::getNome(){
    return this->nome;
}

string Cliente::getCpfOuCnpj(){
    return this->cpf_ou_cnpj;
}

int Cliente::getTipo(){
    return this->tipo;
}

int Cliente::getQtdCompras(){
    return this->qtd_compras;
}

int Cliente::getChavePrimaria(){
    return this->chave_primaria;
}

void Cliente::setNome(string nome){
    this->nome = nome;
}

void Cliente::setCpfOuCnpj(string cpf_ou_cnpj){
    this->cpf_ou_cnpj = cpf_ou_cnpj;
}

void Cliente::setTipo(int tipo){
    this->tipo = tipo;
}

void Cliente::setQtdCompras(int qtd_compras){
    this->qtd_compras = qtd_compras;
}

void Cliente::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}