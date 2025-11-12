//
//****************************************************************************************************
//                                  Cabeçalho da classe VENDEDOR:
//****************************************************************************************************
//

#ifndef VENDEDOR_H
#define VENDEDOR_H

class Vendedor{

    private:
        //---------------------------------------
        // Atributos do vendedor (Dados):
        //---------------------------------------

        string nome;
        string login;
        string senha;
        int chave_primaria;

    public:
        //---------------------------------------
        // Construtor e destrutor:
        //---------------------------------------

        Vendedor(string nome,string login, string senha, int chave_primaria);
        ~Vendedor();

        //---------------------------------------
        // Geters e seters:
        //---------------------------------------

        string getNome();
        string getLogin();
        string getSenha();
        int getChavePrimaria();

        void setNome(string nome);
        void setLogin(string login);
        void setSenha(string senha);
        void setChavePrimaria(int chave_primaria);
};

#endif // VENDEDOR_H