//Dependecias:
#include "desconto.h"

//
//****************************************************************************************************
//                 Implementação dos métodos da classe DESCONTO e suas auxiliares:
//****************************************************************************************************
//

double SemDesconto::executar(double valor) {
    return 1.0f * valor;
}

double ClienteFidelidade::executar(double valor) {
    return 0.95f * valor;
}

double PromocaoEspecial::executar(double valor) {
    return 0.9f * valor;
}

double VendasCorporativas::executar(double valor) {
    return 0.85f * valor;
}

Desconto::Desconto() {
    this->estrategia = nullptr;
}

Desconto::Desconto(Strategy *novaEstrategia) {
    this->estrategia = novaEstrategia;
}

Desconto::~Desconto() {

}

void Desconto::setEstrategia(Strategy *novaEstrategia) {
    this->estrategia = novaEstrategia;
}

Strategy* Desconto::getEstrategia() {
    return this->estrategia;
}

void Desconto::executarEstrategia(double *valor){
    if (this->estrategia != nullptr) {
        *valor = this->estrategia->executar(*valor);
    }
}
