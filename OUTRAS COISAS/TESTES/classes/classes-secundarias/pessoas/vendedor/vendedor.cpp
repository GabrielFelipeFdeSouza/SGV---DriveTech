#include "vendedor.hpp"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VENDEDOR:
//****************************************************************************************************
//

Vendedor::Vendedor(string nome,string login, string senha, int chave_primaria){
    setLogin(login);
    setNome(nome);
    setSenha(senha);
    setChavePrimaria(chave_primaria);
}

Vendedor::~Vendedor(){

}

string Vendedor::getNome(){
    return this->nome;
}

string Vendedor::getLogin(){
    return this->login;
}

string Vendedor::getSenha(){
    return this->senha;
}

int Vendedor::getChavePrimaria(){
    return this->chave_primaria;
}

void Vendedor::setNome(string nome){
    this->nome = nome;
}

void Vendedor::setLogin(string login){
    this->login = login;
}

void Vendedor::setSenha(string senha){
    this->senha = senha;
}

void Vendedor::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}