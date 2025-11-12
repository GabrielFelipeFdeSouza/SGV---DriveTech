#include "gerenciador.hpp"

//
//****************************************************************************************************
//                           Implementação dos métodos da classe GERENCIADOR:
//****************************************************************************************************
//

Gerenciador::Gerenciador(){
    //Chamar o leitor dos CSV
}

Gerenciador* Gerenciador::getPinstance(){
    if(Gerenciador::p_instace == nullptr){
        p_instace = new Gerenciador();
    } //Verifica se a instancia já foi realizada, se não instancia
    return p_instace;
}

//---------------------------------------
// Geters e seters:
//---------------------------------------

int Gerenciador::getTempoLogado(){
    return this->tempo_logado;
}

int Gerenciador::getChaveVendedorLogado(){
    return this->chave_primaria_vendedor_logado;
}

int Gerenciador::getChavePrimariaNovaPosicaoVeiculosEstoque(){
    return this->chave_primaria_nova_posicao_veiculos_estoque;
}

int Gerenciador::getChavePrimariaNovaPosicaoHistoricoVendas(){
    return this->chave_primaria_nova_posicao_historico_vendas;
}

int Gerenciador::getChavePrimariaNovaPosicaoClientesCadastrados(){
    return this->chave_primaria_nova_posicao_clientes_cadastrados;
}

int Gerenciador::getChavePrimariaNovaPosicaoVendedoresCadastrados(){
    return this->chave_primaria_nova_posicao_vendedores_cadastrados;
}

string Gerenciador::getArqVeiculoEstoque(){
    return this->arq_veiculos_estoque;
}

string Gerenciador::getArqHistoricoVendas(){
    return this->arq_historico_vendas;
}

string Gerenciador::getArqClientesCadastrados(){
    return this->arq_clientes_cadastrados;
}

string Gerenciador::getArqVendedoresCadastrados(){
    return this->arq_vendedores_cadastrados;
}

void Gerenciador::setTempoLogado(int tempo_logado){
    this->tempo_logado = tempo_logado;
}

void Gerenciador::setChaveVendedorLogado(int chave_primaria_vendedor_logado){
    this->chave_primaria_vendedor_logado = chave_primaria_vendedor_logado;
}

void Gerenciador::setChavePrimariaNovaPosicaoVeiculosEstoque(int chave_primaria_nova_posicao_veiculos_estoque){
    this->chave_primaria_nova_posicao_veiculos_estoque = chave_primaria_nova_posicao_veiculos_estoque;
}

void Gerenciador::setChavePrimariaNovaPosicaoHistoricoVendas(int chave_primaria_nova_posicao_historico_vendas){
    this->chave_primaria_nova_posicao_historico_vendas = chave_primaria_nova_posicao_historico_vendas;
}

void Gerenciador::setChavePrimariaNovaPosicaoClientesCadastrados(int chave_primaria_nova_posicao_clientes_cadastrados){
    this->chave_primaria_nova_posicao_clientes_cadastrados = chave_primaria_nova_posicao_clientes_cadastrados;
}

void Gerenciador::setChavePrimariaNovaPosicaoVendedoresCadastrados(int chave_primaria_nova_posicao_vendedores_cadastrados){
    this->chave_primaria_nova_posicao_vendedores_cadastrados = chave_primaria_nova_posicao_vendedores_cadastrados;
}

//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                         Métodos especiais:
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//

//---------------------------------------
// veiculos_estoque:
//---------------------------------------

bool Gerenciador::lerArqVeiculoEstoque(){

}

bool Gerenciador::salvarArqVeiculoEstoque(){

}

Veiculo Gerenciador::buscarVeiculo(string tipo_veiculo_busca, string modelo_veiculo_busca, string cor_veiculo_busca, int ano_veiculo_busca){

}

std::vector<Veiculo> Gerenciador::listarEstoqueComFiltros(string filial_filtro, string tipo_veiculo_filtro, string modelo_veiculo_filtro){

}

std::vector<Veiculo> Gerenciador::listarVeiculosDisponiveis(){

}

//---------------------------------------
// historico_vendas:
//---------------------------------------

bool Gerenciador::lerArqHistoricoVendas(){

}

bool Gerenciador::salvarArqHistoricoVendas(){

}

std::vector<Venda> Gerenciador::litarVendas(){

}

bool Gerenciador::novaVenda(Venda* nova_venda){

}

//---------------------------------------
// clientes_cadastrados:
//---------------------------------------

bool Gerenciador::lerArqClientesCadastrados(){

}

bool Gerenciador::salvarArqClientesCadastrados(){

}

bool Gerenciador::cadastrarNovoCliente(Cliente* novo_cliente){

}

std::vector<Cliente> Gerenciador::listarClientes(){

}

Cliente Gerenciador::buscarCliente(int tipo, string cpf_ou_cnpj){

}

//---------------------------------------
// vendedores_cadastrados:
//---------------------------------------

bool Gerenciador::lerArqVendedoresCadastrados(){
    
}

bool Gerenciador::salvarArqVendedoresCadastrados(){

}

string Gerenciador::getNomeVendedorLogado(){

}

bool Gerenciador::fazerLogin(string login, string senha){

}

//--------------------------------------------------------------------------------------------------------

Gerenciador* Gerenciador::p_instace=nullptr; //Colocar em algum lugar do código para anular instancia antes da primeira instancia (Padrao Singleton)

Gerenciador::getPinstance(); //Colocar no construtor do app para gerar instancia (Padrao Singleton)