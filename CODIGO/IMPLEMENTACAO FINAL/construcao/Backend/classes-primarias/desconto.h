#ifndef DESCONTO_H
#define DESCONTO_H

//
//****************************************************************************************************
//                         Cabeçalho da classe DESCONTO e suas auxiliares:
//****************************************************************************************************
//

//Classe de estratégia base, puramente abstrata:
class Strategy {
public:
    virtual double executar(double valor) = 0;
    virtual ~Strategy() = default;
};

//---------------------------------------
//            Estratégias:
//---------------------------------------

class SemDesconto : public Strategy {
public:
    double executar(double valor) override;
};

class ClienteFidelidade : public Strategy {
public:
    double executar(double valor) override;
};

class PromocaoEspecial : public Strategy {
public:
    double executar(double valor) override;
};

class VendasCorporativas : public Strategy {
public:
    double executar(double valor) override;
};


//---------------------------------------
//     Classe mãe que gerencias:
//---------------------------------------

class Desconto {
private:
    Strategy* estrategia;

public:
    Desconto();
    Desconto(Strategy *novaEstrategia);
    ~Desconto();

    void setEstrategia(Strategy *novaEstrategia);
    Strategy* getEstrategia();

    void executarEstrategia(double *valor);
};

#endif // DESCONTO_H
