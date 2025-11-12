//
//****************************************************************************************************
//                                  Cabeçalho da classe VENDA:
//****************************************************************************************************
//

#ifndef VENDA_H
#define VENDA_H

class Venda{

    private:
        //---------------------------------------
        // Atributos da venda (Dados):
        //---------------------------------------

        int chave_primaria_cliente; //Referencia o cliente que fez a compra
        int chave_primaria_vendedor; //Referencia o vendedor que fez a venda
        int chave_primaria_veiculo; //Referencia o veiculo objeto da venda
        double desconto;
        string filial;
        double valor_final; 
        double valor_entrada;
        string status;
        int chave_primaria;

    public:
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Venda(int chave_primaria_cliente, int chave_primaria_vendedor, int chave_primaria_veiculo, double desconto, string filial, double valor_final, double valor_entrada, string status), int chave_primaria;
        ~Venda();

        //---------------------------------------
        // Geters e seters:
        //---------------------------------------

        int getChavePrimariaCliente();
        int getChavePrimariaVendedor();
        int getChavePrimariaVeiculo();
        double getDesconto();
        string getFilial();
        double getValorFinal();
        double getValorEntrada();
        string getStatus();
        int getChavePrimaria();


        void setChavePrimariaCliente(int chave_primaria_cliente);
        void setChavePrimariaVendedor(int chave_primaria_vendedor);
        void setChavePrimariaVeiculo(int chave_primaria_veiculo);
        void setDesconto(double desconto);
        void setFilial(string filial);
        void setValorFinal(double valor_final);
        void setValorEntrada(double valor_entrada);
        void setStatus(string status);
        void setChavePrimaria(int chave_primaria);
};

#endif // VENDA_H