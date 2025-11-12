#ifndef GERENCIADOR_H
#define GERENCIADOR_H

//
//****************************************************************************************************
//                                Cabeçalho da classe GERENCIADOR:
//****************************************************************************************************
//

//Dependencias:
#include "../classes-secundarias/venda.h"
#include "../classes-secundarias/cliente.h"
#include "../classes-secundarias/vendedor.h"
#include "../classes-secundarias/veiculo.h"
#include "../classes-secundarias/moto.h"
#include "../classes-secundarias/carro.h"
#include <vector>
#include <QString>

class Gerenciador{

private:
    //---------------------------------------
    //Dependencias de construção (Padrão Singleton):
    //---------------------------------------

    static Gerenciador* p_instace; //Instancia unica dessa classe
    Gerenciador(); //Construtor privado, mantendo o padrão de unica instancia

    //---------------------------------------
    // Atributos do gerenciador (Dados):
    //---------------------------------------

    std::vector<Veiculo*> veiculos_estoque;
    std::vector<Venda*> historico_vendas;
    std::vector<Cliente*> clientes_cadastrados;
    std::vector<Vendedor*> vendedores_cadastrados;

    int tempo_logado;
    int tentativas_login = 0;
    int chave_primaria_vendedor_logado = -1; //Chave do vendedor logado, se não logado = -1

    //Chaves primarias livres, i.e, novas posições disponíveis para cadastro nos vetores e arquivos, por padrao no inicio 0:
    int chave_primaria_nova_posicao_veiculos_estoque = 0;
    int chave_primaria_nova_posicao_historico_vendas = 0;
    int chave_primaria_nova_posicao_clientes_cadastrados = 0;
    int chave_primaria_nova_posicao_vendedores_cadastrados = 0;

    //Caminho dos arquivos CSV para leitura e escrita dos dados (persistencia):
    QString arq_veiculos_estoque = "../../Arquivos/Arq_estoque.csv";
    QString arq_historico_venda = "../../Arquivos/Arq_vendas.csv";
    QString arq_clientes_cadastrados = "../../Arquivos/Arq_clientes.csv";
    QString arq_vendedores_cadastrados = "../../Arquivos/Arq_vendedores.csv";

public:
    //---------------------------------------
    //Dependencias de construção (Padrão Singleton):
    //---------------------------------------

    static Gerenciador* getPinstance(); //Get instance (Padrão Singleton)

    ~Gerenciador(); //Destrutor publico

    //---------------------------------------
    // Geters e seters:
    //---------------------------------------

    int getTempoLogado();
    int getTentativasLogin();
    int getChaveVendedorLogado();

    int getChavePrimariaNovaPosicaoVeiculosEstoque();
    int getChavePrimariaNovaPosicaoHistoricoVendas();
    int getChavePrimariaNovaPosicaoClientesCadastrados();
    int getChavePrimariaNovaPosicaoVendedoresCadastrados();

    QString getArqVeiculoEstoque();
    QString getArqHistoricoVendas();
    QString getArqClientesCadastrados();
    QString getArqVendedoresCadastrados();

    void setTempoLogado(int tempo_logado);
    void setTentativasLogin(int tentativas_login);
    void setChaveVendedorLogado(int chave_primaria_vendedor_logado);

    void setChavePrimariaNovaPosicaoVeiculosEstoque(int chave_primaria_nova_posicao_veiculos_estoque);
    void setChavePrimariaNovaPosicaoHistoricoVendas(int chave_primaria_nova_posicao_historico_vendas);
    void setChavePrimariaNovaPosicaoClientesCadastrados(int chave_primaria_nova_posicao_clientes_cadastrados);
    void setChavePrimariaNovaPosicaoVendedoresCadastrados(int chave_primaria_nova_posicao_vendedores_cadastrados);

    std::vector<Veiculo*>* getVeiculosEstoque();
    std::vector<Venda*>* getHistoricoVendas();
    std::vector<Cliente*>* getClientesCadastrados();
    std::vector<Vendedor*>* getVendedoresCadastrados();

    //
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    //                         Métodos especiais:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    //

    //---------------------------------------
    // veiculos_estoque:
    //---------------------------------------

    bool lerArqVeiculoEstoque();

    Veiculo* buscarVeiculo(QString tipo_veiculo_busca, QString modelo_veiculo_busca, QString cor_veiculo_busca, int ano_veiculo_busca);
    Veiculo* buscarVeiculo(int chave_primaria);
    std::vector<Veiculo*> listarEstoqueComFiltros(QString tipo_veiculo_filtro, QString modelo_veiculo_filtro, QString filial);
    std::vector<Veiculo*> listarVeiculosDisponiveis(QString tipo_veiculo_filtro);

    //---------------------------------------
    // historico_vendas:
    //---------------------------------------

    bool lerArqHistoricoVendas();
    bool salvarArqHistoricoVendas();

    std::vector<Venda> litarVendasOrdenadas();
    bool buscarDisponibilidadeVeiculo(int chave_veiculo_procura);

    //---------------------------------------
    // clientes_cadastrados:
    //---------------------------------------

    bool lerArqClientesCadastrados();
    bool salvarArqClientesCadastrados();

    bool cadastrarNovoCliente(Cliente* novo_cliente);
    std::vector<Cliente> listarClientes();
    Cliente buscarCliente(int tipo, QString cpf_ou_cnpj);
    Cliente buscarCliente(int chave_primaria_cliente);

    //---------------------------------------
    // vendedores_cadastrados:
    //---------------------------------------

    bool lerArqVendedoresCadastrados();

    QString getNomeVendedorLogado();
    bool fazerLogin(QString login, QString senha);
};

#endif // GERENCIADOR_H
