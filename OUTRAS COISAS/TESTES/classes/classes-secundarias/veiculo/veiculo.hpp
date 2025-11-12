//
//****************************************************************************************************
//                                 Cabeçalho da classe VEICULO:
//****************************************************************************************************
//

#ifndef VEICULO_H
#define VEICULO_H

class Veiculo{

    private:
        //---------------------------------------
        // Atributos do veiculo (Dados):
        //---------------------------------------
        double valor;
        string modelo;
        int ano;
        string cor;
        int chave_primaria;
        string status_disponibilidade;

    public:
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Veiculo(double valor, string modelo, int ano, string cor, int chave_primaria);
        ~Veiculo();
        
        //---------------------------------------
        // Geters e seters:
        //---------------------------------------

        double getValor();
        string getModelo();
        int getAno();
        string getCor();
        int getChavePrimaria();
        string getStatusDisponibilidade();

        void setValor(double valor);
        void setModelo(string modelo);
        void setAno(int ano);
        void setCor(string cor);
        void setChavePrimaria(int chave_primaria);
        void setStatusDisponibilidade(string status_disponibilidade);
        
        //---------------------------------------
        // Métodos especiais:
        //---------------------------------------

        virtual string getTipo()=0; //Método polimorfo para obter o tipo de veículo (carro, moto)
};

#endif // VEICULO_H
