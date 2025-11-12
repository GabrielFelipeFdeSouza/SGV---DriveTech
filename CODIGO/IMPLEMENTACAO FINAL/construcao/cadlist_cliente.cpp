//Dependencias:
#include "cadlist_cliente.h"
#include "ui_cadlist_cliente.h"
#include <QTabBar>
#include <QMessageBox>
#include <QDebug>
#include <QRegularExpression>
#include "./Backend/classes-primarias/gerenciador.h"
#include <QScreen>

//
//****************************************************************************************************
//                         Implementação da tela / métodos CAD_LIST CLIENTES:
//****************************************************************************************************
//

//---------------------------------------
//        Construtor e destrutor:
//---------------------------------------

CadLIst_Cliente::CadLIst_Cliente(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CadLIst_Cliente)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowMaximizeButtonHint); //Flag que desabilita o botao de maximizar
    ui->tabWidget->tabBar()->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do navbar
    ui->voltar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->cadastrar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->radioCnpj->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->radioCpf->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao

    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);

    //Seta o radio de CPF como ativo na primeira abertura:
    ui->radioCpf->setChecked(true);
    this->mudarTipo();

    this->carregarTabela(); //Carrega a tabela ao iniciar a tela
}

CadLIst_Cliente::~CadLIst_Cliente()
{
    delete ui;
}

//---------------------------------------
//         Getters e setters:
//---------------------------------------

int CadLIst_Cliente::getTipoCliente(){
    return this->tipo_cliente;
}

void CadLIst_Cliente::setTipoCliente(int tipo_cliente){
    this->tipo_cliente = tipo_cliente;
}

//---------------------------------------
//           Slots da UI:
//---------------------------------------

void CadLIst_Cliente::on_voltar_clicked()
{
    this->close();
}

void CadLIst_Cliente::on_cadastrar_clicked() //Colocar TRY CATCH
{
    this->cadastrar();
}

void CadLIst_Cliente::on_radioCpf_clicked()
{
    this->mudarTipo();
}


void CadLIst_Cliente::on_radioCnpj_clicked()
{
    this->mudarTipo();
}

void CadLIst_Cliente::on_entradaNome_returnPressed()
{
    ui->entradaCpf_Cnpj->setFocus();
}


void CadLIst_Cliente::on_entradaCpf_Cnpj_returnPressed()
{
    this->cadastrar();
}


//---------------------------------------
//         Métodos especiais:
//---------------------------------------

//Função que muda o tipo de cliente que esta sendo cadastrado:
void CadLIst_Cliente::mudarTipo(){

    ui->entradaCpf_Cnpj->clear(); //Sempre limpa o campo

    //Dependendo do radio selecionado, troca o tipo de entrada de cliente:
    if(ui->radioCpf->isChecked()){
        ui->campo_txt_2->setText("CPF:");
        ui->entradaCpf_Cnpj->setInputMask("000.000.000-00;0");
        this->setTipoCliente(0);
    } else{
        ui->campo_txt_2->setText("CNPJ:");
        ui->entradaCpf_Cnpj->setInputMask("00.000.000/0000-00;0");
        this->setTipoCliente(1);
    }
}

//----------------------------------------------------

//Função que cadastra o cliente na base de dados:
void CadLIst_Cliente::cadastrar(){
    //Se o nome for muito curto, pede para mudar:
    if(ui->entradaNome->text().length() < 4){
        qDebug() << "[GERENCIADOR]: Erro de cadastro de novo cliente: Nome inválido, deve ter ao menos 4 caracteres.";
        QMessageBox::warning(this, "Erro de cadastro de novo cliente", "O nome deve ter pelo menos 4 caracteres.");
        return;
    }

    //Se o campo de cpf/cnpj for vazio, pede para mudar:
    if(limparCpfCnpj(ui->entradaCpf_Cnpj->text()).isEmpty()){
        qDebug() << "[GERENCIADOR]: Erro de cadastro de novo cliente: CPF/CNPJ não pode estar vazio.";
        QMessageBox::warning(this, "Erro de cadastro de novo cliente", "CPF/CNPJ não pode estar vazio.");
        return;
    }

    //Verifica se já há um cliente registrado com o tal cpf ou cnpJ:
    if(Gerenciador::getPinstance()->buscarCliente(this->getTipoCliente(), ui->entradaCpf_Cnpj->displayText()).getChavePrimaria() != -1){
        qDebug() << "[GERENCIADOR]: Erro de cadastro de novo cliente: Cliente já cadastrado com esse CPF/CNPJ.";
        QMessageBox::warning(this, "Erro de cadastro de novo cliente", "Cliente já cadastrado com esse CPF/CNPJ.");
        return;
    } //Se a chave retornada for -1 no objeto signifcia que ele não existe no vetor

    //Se passou nas verificações insere o registro:
    Cliente* novo_cliente = new Cliente(ui->entradaNome->text(), ui->entradaCpf_Cnpj->displayText(), this->getTipoCliente(), 0, Gerenciador::getPinstance()->getChavePrimariaNovaPosicaoClientesCadastrados());

    //Setando nova posição de chave primaria de clientes livre:
    Gerenciador::getPinstance()->setChavePrimariaNovaPosicaoClientesCadastrados(Gerenciador::getPinstance()->getChavePrimariaNovaPosicaoClientesCadastrados() + 1);

    bool resultado = Gerenciador::getPinstance()->cadastrarNovoCliente(novo_cliente); //Adiciona o cliente ao vetor

    if(resultado){
        QMessageBox::information(this, "Cadastro de cliente", "O novo cadastro foi inserido na base de dados.");
    }

    //Limpa os campos:
    ui->entradaCpf_Cnpj->clear();
    ui->entradaNome->clear();

    this->carregarTabela(); //Regera a tabela
}

//----------------------------------------------------

//Implementação de função de limpeza de campos de cpf e cnpj para comparação:
QString limparCpfCnpj(const QString entrada) {
    QString limpa = entrada;
    limpa.remove(QRegularExpression("[^0-9]")); //Remove tudo que não é digito
    return limpa;
}

//----------------------------------------------------

//Implementação da função que gera a tabela:
void CadLIst_Cliente::carregarTabela(){

    ui->tabela->setRowCount(0); //Zera a tabela para regerar ela sempre que haver modificações

    int contador_qtd_registros = 0;

    //Pega os clientes da base de dados e chama a função para adicionar na tabela:
    for(auto& c : Gerenciador::getPinstance()->listarClientes()){
        this->adicionarClienteTabela(&c);
        contador_qtd_registros++;
    }

    //Redimensiona a tabela:
    ui->tabela->resizeColumnsToContents();
    ui->tabela->resizeRowsToContents();

    ui->quantidadeRegistros->setText(QString("Quantidade de registros: %1").arg(contador_qtd_registros));
}

//----------------------------------------------------

//Implementação da função que insere dados na tabela:
void CadLIst_Cliente::adicionarClienteTabela(Cliente* cliente_tabela)
{
    //Busca uma posição livre e inicia ela na tabela:
    int novaLinha = ui->tabela->rowCount();
    ui->tabela->insertRow(novaLinha);

    //Pega o nome do cliente e cria o item:
    QTableWidgetItem *itemNome = new QTableWidgetItem(cliente_tabela->getNome());

    //Pega o Tipo e transforma e então coloca num item:
    QString tipoClienteStr = "Indefinido"; //Por padrão
    if (cliente_tabela->getTipo() == 0) {
        tipoClienteStr = "Pessoa Física";
    } else if (cliente_tabela->getTipo() == 1) {
        tipoClienteStr = "Pessoa Jurídica";
    }

    QTableWidgetItem *itemTipo = new QTableWidgetItem(tipoClienteStr);

    //Pega o CPF/CNPJ e cria o item:
    QTableWidgetItem *itemCPFCNPJ = new QTableWidgetItem(cliente_tabela->getCpfOuCnpj());

    //Pega a Quantidade de compras, transforma para string e coloca num item:
    QTableWidgetItem *itemQtdCompras = new QTableWidgetItem(QString::number(cliente_tabela->getQtdCompras()));

    //Alinhamento dos itens:
    itemNome->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    itemCPFCNPJ->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    itemTipo->setTextAlignment(Qt::AlignCenter);
    itemQtdCompras->setTextAlignment(Qt::AlignCenter);

    //Define flags para que as células não sejam editáveis:
    Qt::ItemFlags flags = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    itemNome->setFlags(flags);
    itemCPFCNPJ->setFlags(flags);
    itemTipo->setFlags(flags);
    itemQtdCompras->setFlags(flags);

    //Inserção dos dados na ordem:
    ui->tabela->setItem(novaLinha, 0, itemNome);
    ui->tabela->setItem(novaLinha, 1, itemTipo);
    ui->tabela->setItem(novaLinha, 2, itemCPFCNPJ);
    ui->tabela->setItem(novaLinha, 3, itemQtdCompras);
}