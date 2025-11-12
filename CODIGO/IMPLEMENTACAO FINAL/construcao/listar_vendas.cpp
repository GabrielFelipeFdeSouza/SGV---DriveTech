//Dependencias:
#include "listar_vendas.h"
#include "ui_listar_vendas.h"
#include <QScreen>
#include "./Backend/classes-secundarias/venda.h"
#include "./Backend/classes-primarias/gerenciador.h"

//
//****************************************************************************************************
//                         Implementação da tela / métodos LISTAR VENDAS:
//****************************************************************************************************
//

//---------------------------------------
//        Construtor e destrutor:
//---------------------------------------

listar_vendas::listar_vendas(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::listar_vendas)
{
    ui->setupUi(this);

    ui->voltar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao

    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);

    this->carregarTabela(); //Carrega a tabela ao abrir a tela

}

listar_vendas::~listar_vendas()
{
    delete ui;
}

//---------------------------------------
//           Slots da UI:
//---------------------------------------

void listar_vendas::on_voltar_clicked()
{
    this->close();
}

//---------------------------------------
//         Métodos especiais:
//---------------------------------------

//Implementação da função que gera a tabela:
void listar_vendas::carregarTabela(){

    ui->tabela->setRowCount(0); //Zera a tabela para regerar ela sempre que haver modificações

    int contador_qtd_registros = 0;

    //Para cada venda no vetor das vendas insere na tabela:
    for(auto& v : Gerenciador::getPinstance()->litarVendasOrdenadas()){
        this->adicionarVendaTabela(&v);
        contador_qtd_registros++;
    }

    //Redimensiona a tabela:
    ui->tabela->resizeColumnsToContents();
    ui->tabela->resizeRowsToContents();

    ui->quantidadeRegistros->setText(QString("Quantidade de registros: %1").arg(contador_qtd_registros));
}

//----------------------------------------------------

//Implementação da função que insere dados na tabela:
void listar_vendas::adicionarVendaTabela(Venda* venda)
{
    //Busca uma posição livre e inicia ela na tabela:
    int novaLinha = ui->tabela->rowCount();
    ui->tabela->insertRow(novaLinha);

    Veiculo* veiculo = Gerenciador::getPinstance()->buscarVeiculo(venda->getChavePrimariaVeiculo());

    Cliente cliente = Gerenciador::getPinstance()->buscarCliente(venda->getChavePrimariaCliente());

    Vendedor* vendedor = Gerenciador::getPinstance()->getVendedoresCadastrados()->at(venda->getChavePrimariaVendedor());

    //Pega a data e cria um item:
    QTableWidgetItem *itemData = new QTableWidgetItem(venda->getData().toString());

    //Pega o nome do cliente e cria um item:
    QTableWidgetItem *itemNomeCliente = new QTableWidgetItem(cliente.getNome());

    //Pega o CPF/CNPJ do cliente e cria um item:
    QTableWidgetItem *itemCPF_CNPJ = new QTableWidgetItem(cliente.getCpfOuCnpj());

    //Pega o tipo do veiculo cria um item:
    QTableWidgetItem *itemTipoVeiculo = new QTableWidgetItem(veiculo->getTipo());

    //Pega o modelo do veiculo cria um item:
    QTableWidgetItem *itemModeloVeiculo = new QTableWidgetItem(veiculo->getModelo() + " | " + QString::number(veiculo->getAno()) + " | " + veiculo->getCor());

    //Pega o nome do vendedor cria um item:
    QTableWidgetItem *itemNomeVendedor = new QTableWidgetItem(vendedor->getNome());

    //Pega o valor orginila e cria um item:
    QTableWidgetItem *itemValor = new QTableWidgetItem(QString::number(veiculo->getValor()));

    //Pega o valor do desconto e cria um item:
    QTableWidgetItem *itemValorDesconto = new QTableWidgetItem(QString::number(venda->getDesconto()));

    //Pega o valor final e cria um item:
    QTableWidgetItem *valorFinal = new QTableWidgetItem(QString::number(venda->getValorFinal()));

    //Pega a filial e cria um item:
    QTableWidgetItem *itemFilial = new QTableWidgetItem(veiculo->getFilial());

    //Cria um item de Status:
    QTableWidgetItem *itemStatus = new QTableWidgetItem("Venda Concluida");
    itemStatus->setData(Qt::ForegroundRole, QBrush(QColor("#75b545")));

    //Alinhamento dos itens:
    itemData->setTextAlignment(Qt::AlignCenter);
    itemNomeCliente->setTextAlignment(Qt::AlignCenter);
    itemCPF_CNPJ->setTextAlignment(Qt::AlignCenter);
    itemTipoVeiculo->setTextAlignment(Qt::AlignCenter);
    itemModeloVeiculo->setTextAlignment(Qt::AlignCenter);
    itemNomeVendedor->setTextAlignment(Qt::AlignCenter);
    itemValor->setTextAlignment(Qt::AlignCenter);
    itemValorDesconto->setTextAlignment(Qt::AlignCenter);
    valorFinal->setTextAlignment(Qt::AlignCenter);
    itemFilial->setTextAlignment(Qt::AlignCenter);
    itemStatus->setTextAlignment(Qt::AlignCenter);

    //Define flags para que as células não sejam editáveis:
    Qt::ItemFlags flags = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    itemData->setFlags(flags);
    itemNomeCliente->setFlags(flags);
    itemCPF_CNPJ->setFlags(flags);
    itemTipoVeiculo->setFlags(flags);
    itemModeloVeiculo->setFlags(flags);
    itemNomeVendedor->setFlags(flags);
    itemValor->setFlags(flags);
    itemValorDesconto->setFlags(flags);
    valorFinal->setFlags(flags);
    itemFilial->setFlags(flags);
    itemStatus->setFlags(flags);

    //Inserção dos dados na ordem:
    ui->tabela->setItem(novaLinha, 0, itemData);
    ui->tabela->setItem(novaLinha, 1, itemNomeCliente);
    ui->tabela->setItem(novaLinha, 2, itemCPF_CNPJ);
    ui->tabela->setItem(novaLinha, 3, itemTipoVeiculo);
    ui->tabela->setItem(novaLinha, 4, itemModeloVeiculo);
    ui->tabela->setItem(novaLinha, 5, itemNomeVendedor);
    ui->tabela->setItem(novaLinha, 6, itemValor);
    ui->tabela->setItem(novaLinha, 7, itemValorDesconto);
    ui->tabela->setItem(novaLinha, 8, valorFinal);
    ui->tabela->setItem(novaLinha, 9, itemFilial);
    ui->tabela->setItem(novaLinha, 10, itemStatus);
}
