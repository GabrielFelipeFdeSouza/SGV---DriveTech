//
//****************************************************************************************************
//                                Cabeçalho da classe GERENCIADOR:
//****************************************************************************************************
//

#ifndef GERENCIADOR_H
#define GERENCIADOR_H

#include "venda.hpp"
#include "cliente.hpp"
#include "vendedor.hpp"
#include "veiculo.hpp"
#include <vector>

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
        int chave_primaria_vendedor_logado = -1; //Chave do vendedor logado, se não logado = -1

        //Chaves primarias livres, i.e, novas posições disponíveis para cadastro nos vetores e arquivos, por padrao no inicio 0:
        int chave_primaria_nova_posicao_veiculos_estoque = 0;
        int chave_primaria_nova_posicao_historico_vendas = 0;
        int chave_primaria_nova_posicao_clientes_cadastrados = 0;
        int chave_primaria_nova_posicao_vendedores_cadastrados = 0;

        //Caminho dos arquivos CSV para leitura e escrita dos dados (persistencia):
        string arq_veiculos_estoque;
        string arq_historico_vendas;
        string arq_clientes_cadastrados;
        string arq_vendedores_cadastrados;

    public:
        //---------------------------------------
        //Dependencias de construção (Padrão Singleton):
        //---------------------------------------
        
        static Gerenciador* getPinstance(); //Get instance (Padrão Singleton)

        //---------------------------------------
        // Geters e seters:
        //---------------------------------------

        int getTempoLogado();
        int getChaveVendedorLogado();

        int getChavePrimariaNovaPosicaoVeiculosEstoque();
        int getChavePrimariaNovaPosicaoHistoricoVendas();
        int getChavePrimariaNovaPosicaoClientesCadastrados();
        int getChavePrimariaNovaPosicaoVendedoresCadastrados();

        string getArqVeiculoEstoque();
        string getArqHistoricoVendas();
        string getArqClientesCadastrados();
        string getArqVendedoresCadastrados();

        void setTempoLogado(int tempo_logado);
        void setChaveVendedorLogado(int chave_primaria_vendedor_logado);

        void setChavePrimariaNovaPosicaoVeiculosEstoque(int chave_primaria_nova_posicao_veiculos_estoque);
        void setChavePrimariaNovaPosicaoHistoricoVendas(int chave_primaria_nova_posicao_historico_vendas);
        void setChavePrimariaNovaPosicaoClientesCadastrados(int chave_primaria_nova_posicao_clientes_cadastrados);
        void setChavePrimariaNovaPosicaoVendedoresCadastrados(int chave_primaria_nova_posicao_vendedores_cadastrados);

        //
        //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        //                         Métodos especiais:
        //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        //

        //---------------------------------------
        // veiculos_estoque:
        //---------------------------------------

        bool lerArqVeiculoEstoque();

        Veiculo buscarVeiculo(string tipo_veiculo_busca, string modelo_veiculo_busca, string cor_veiculo_busca, int ano_veiculo_busca);
        std::vector<Veiculo> listarEstoqueComFiltros(string filial_filtro, string tipo_veiculo_filtro, string modelo_veiculo_filtro);
        std::vector<Veiculo> listarVeiculosDisponiveis();

        //---------------------------------------
        // historico_vendas:
        //---------------------------------------

        bool lerArqHistoricoVendas();
        bool salvarArqHistoricoVendas();

        std::vector<Venda> litarVendas();
        bool novaVenda(Venda* nova_venda);

        //---------------------------------------
        // clientes_cadastrados:
        //---------------------------------------

        bool lerArqClientesCadastrados();
        bool salvarArqClientesCadastrados();

        bool cadastrarNovoCliente(Cliente* novo_cliente);
        std::vector<Cliente> listarClientes();
        Cliente buscarCliente(int tipo, string cpf_ou_cnpj);

        //---------------------------------------
        // vendedores_cadastrados:
        //---------------------------------------

        bool lerArqVendedoresCadastrados();
        bool salvarArqVendedoresCadastrados();

        string getNomeVendedorLogado();
        bool fazerLogin(string login, string senha);
};

#endif // GERENCIADOR_H