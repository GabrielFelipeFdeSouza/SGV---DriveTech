//
//****************************************************************************************************
//                                 Cabeçalho da classe CLIENTE:
//****************************************************************************************************
//

#ifndef CLIENTE_H
#define CLIENTE_H

class Cliente{

    private:
        //---------------------------------------
        // Atributos do cliente (Dados):
        //---------------------------------------

        string nome;
        string cpf_ou_cnpj;
        int tipo; // 0 -> Fisico, 1 -> Corporativo
        int qtd_compras;
        int chave_primaria;

    public: 
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Cliente(string nome, string cpf_ou_cnpj, int tipo, int qtd_compras, int chave_primaria);
        ~Cliente();

        //---------------------------------------
        // Geters e seters:
        //---------------------------------------

        string getNome();
        string getCpfOuCnpj();
        int getTipo();
        int getQtdCompras();
        int getChavePrimaria();

        void setNome(string nome);
        void setCpfOuCnpj(string cpf_ou_cnpj);
        void setTipo(int tipo);
        void setQtdCompras(int qtd_compras);
        void setChavePrimaria(int chave_primaria);
};

#endif // CLIENTE_H