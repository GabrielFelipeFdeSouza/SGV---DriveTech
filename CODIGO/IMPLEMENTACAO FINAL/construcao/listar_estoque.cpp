//Dependencias:
#include "listar_estoque.h"
#include "ui_listar_estoque.h"
#include "./Backend/classes-primarias/gerenciador.h"
#include <qscreen.h>

//
//****************************************************************************************************
//                         Implementação da tela / métodos LISTAR ESTOQUE:
//****************************************************************************************************
//

//---------------------------------------
//        Construtor e destrutor:
//---------------------------------------

listar_estoque::listar_estoque(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::listar_estoque)
{
    ui->setupUi(this);
    ui->voltar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->entradaTipo->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do combobox
    ui->listar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao

    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);

    this->carregarTabela(); //Carrega a tabela ao entrar na tela
}

listar_estoque::~listar_estoque()
{
    delete ui;
}

//---------------------------------------
//           Slots da UI:
//---------------------------------------

void listar_estoque::on_voltar_clicked()
{
    this->close();
}

void listar_estoque::on_listar_clicked()
{
    this->carregarTabela();
}


void listar_estoque::on_entradaModelo_returnPressed()
{
    this->carregarTabela();
}

//---------------------------------------
//         Métodos especiais:
//---------------------------------------

//Implementação da função que gera a tabela:
void listar_estoque::carregarTabela(){

    ui->tabela->setRowCount(0); //Zera a tabela para regerar ela sempre que haver modificações

    int contador_qtd_registros = 0;

    //Pega os veiculos da base de dados e chama a função para adicionar na tabela:
    for(auto* v : Gerenciador::getPinstance()->listarEstoqueComFiltros(ui->entradaTipo->currentText(), ui->entradaModelo->text(), ui->entradaFilial->currentText())){
        this->adicionarVeiculoTabela(v);
        contador_qtd_registros++;
    }

    //Redimensiona a tabela:
    ui->tabela->resizeColumnsToContents();
    ui->tabela->resizeRowsToContents();

    ui->quantidadeRegistros->setText(QString("Quantidade de registros: %1").arg(contador_qtd_registros));
}

//----------------------------------------------------

//Implementação da função que insere dados na tabela:
void listar_estoque::adicionarVeiculoTabela(Veiculo* veiculo)
{
    //Busca uma posição livre e inicia ela na tabela:
    int novaLinha = ui->tabela->rowCount();
    ui->tabela->insertRow(novaLinha);

    //Pega o tipo do veiculo e cria um item:
    QTableWidgetItem *itemTipo = new QTableWidgetItem(veiculo->getTipo());

    //Pega a filial e cria um item:
    QTableWidgetItem *itemFilial = new QTableWidgetItem(veiculo->getFilial());

    //Pega o modelo do veiculo e cria um item:
    QTableWidgetItem *itemModelo = new QTableWidgetItem(veiculo->getModelo());

    //Pega o valor e cria o item:
    QTableWidgetItem *itemValor = new QTableWidgetItem(QString::number(veiculo->getValor()));

    //Pega o ano, transforma em string e coloca num item:
    QTableWidgetItem *itemAno = new QTableWidgetItem(QString::number(veiculo->getAno()));

    //Pega a cor e coloca num item:
    QTableWidgetItem *itemCor = new QTableWidgetItem(veiculo->getCor());

    //Pega o status e coloca num item:
    bool status = veiculo->getStatusDisponibilidade();

    QTableWidgetItem *itemStatus = new QTableWidgetItem("XXX");

    //Cor da celula de status:
    if (status) {
        itemStatus->setText("Disponível");
        itemStatus->setData(Qt::ForegroundRole, QBrush(QColor("#75b545")));
    } else {
        itemStatus->setText("Vendido");
        itemStatus->setData(Qt::ForegroundRole, QBrush(QColor("#F58427")));
    }

    //Alinhamento dos itens:
    itemTipo->setTextAlignment(Qt::AlignCenter);
    itemFilial->setTextAlignment(Qt::AlignCenter);
    itemModelo->setTextAlignment(Qt::AlignCenter);
    itemValor->setTextAlignment(Qt::AlignCenter);
    itemAno->setTextAlignment(Qt::AlignCenter);
    itemCor->setTextAlignment(Qt::AlignCenter);
    itemStatus->setTextAlignment(Qt::AlignCenter);

    //Define flags para que as células não sejam editáveis:
    Qt::ItemFlags flags = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    itemTipo->setFlags(flags);
    itemFilial->setFlags(flags);
    itemModelo->setFlags(flags);
    itemValor->setFlags(flags);
    itemAno->setFlags(flags);
    itemCor->setFlags(flags);
    itemStatus->setFlags(flags);

    //Inserção dos dados na ordem:
    ui->tabela->setItem(novaLinha, 0, itemTipo);
    ui->tabela->setItem(novaLinha, 1, itemFilial);
    ui->tabela->setItem(novaLinha, 2, itemModelo);
    ui->tabela->setItem(novaLinha, 3, itemAno);
    ui->tabela->setItem(novaLinha, 4, itemValor);
    ui->tabela->setItem(novaLinha, 5, itemCor);
    ui->tabela->setItem(novaLinha, 6, itemStatus);
}
