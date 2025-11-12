//Dependencias:
#include "cadastrar_venda.h"
#include "ui_cadastrar_venda.h"
#include <QScreen>
#include <QDebug>
#include "./Backend/classes-primarias/gerenciador.h"
#include <QMessageBox>
#include <QDate>
#include "./Backend/classes-primarias/desconto.h"
#include <algorithm>

//
//****************************************************************************************************
//                            Implementação da tela / métodos CADASTRO VENDAS:
//****************************************************************************************************
//

//---------------------------------------
//       Construtror e destrutor:
//---------------------------------------

cadastrar_venda::cadastrar_venda(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::cadastrar_venda)
{
    ui->setupUi(this);
    ui->voltar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->radioCnpj->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->radioCpf->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->cadastrar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->entradaTipo->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do comboBox
    ui->entradaModelo->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do comboBox
    ui->entradaPagamento->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do comboBox
    ui->entradaDesconto->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do comboBox
    ui->entradaFilial->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do comboBox
    ui->entradaData->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima da data

    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);

    //Seta o radio de CPF como ativo na primeira abertura:
    ui->radioCpf->setChecked(true);
    this->mudarTipo();

    this->construirComboModelo(); //Constroi os modelos na abertura

    this->validar_desconto(); //Valida na abertura
}

cadastrar_venda::~cadastrar_venda()
{
    delete ui;
}

//---------------------------------------
//         Getters e setters:
//---------------------------------------

int cadastrar_venda::getTipoCliente(){
    return this->tipo_cliente;
}

void cadastrar_venda::setTipoCliente(int tipo_cliente){
    this->tipo_cliente = tipo_cliente;
}

//---------------------------------------
//            Slots da UI:
//---------------------------------------

void cadastrar_venda::on_voltar_clicked()
{
    this->close();
}


void cadastrar_venda::on_radioCpf_clicked()
{
    this->mudarTipo();
}

void cadastrar_venda::on_radioCnpj_clicked()
{
    this->mudarTipo();
}

void cadastrar_venda::on_entradaCpf_Cnpj_textChanged(const QString &arg1)
{
    this->validar_cliente();
}

void cadastrar_venda::on_entradaTipo_currentTextChanged(const QString &arg1)
{
    this->construirComboModelo();
}

void cadastrar_venda::on_entradaDesconto_currentTextChanged(const QString &arg1)
{
    this->validar_desconto();
}


void cadastrar_venda::on_entradaData_dateChanged(const QDate &date)
{
    qDebug() << date.day();
}

void cadastrar_venda::on_cadastrar_clicked()
{
    this->cadastrar();
}

void cadastrar_venda::on_entradaCpf_Cnpj_returnPressed()
{
    ui->entradaTipo->setFocus();
}


//---------------------------------------
//         Métodos especiais:
//---------------------------------------

//Função que valida se o cliente esta na base de dados:
bool cadastrar_venda::validar_cliente(){
    //Executa a busca pelo gerenciador:
    if (Gerenciador::getPinstance()->buscarCliente(cadastrar_venda::getTipoCliente(), ui->entradaCpf_Cnpj->displayText()).getChavePrimaria() != -1)
    {
        ui->resposta_cliente->setText("O cliente está cadastrado!");
        ui->resposta_cliente->setStyleSheet("color: green;");
        this->validar_desconto();
        return true;
    }
    else
    {
        ui->resposta_cliente->setText("Cliente não encontrado!");
        ui->resposta_cliente->setStyleSheet("color: red;");
        return false;
    }
}

//----------------------------------------------------

//Função que muda o tipo de cliente que esta sendo usado:
void cadastrar_venda::mudarTipo(){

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

//Função que coloca os veiculos no combobox:
void cadastrar_venda::construirComboModelo(){
    ui->entradaModelo->clear(); // Zera o comboBox para reuso

    //Constroi os modelos a partir do tipo de veiculo:
    if(ui->entradaTipo->currentText() == "Carro") {
        std::vector<Veiculo*> pesquisa = Gerenciador::getPinstance()->listarVeiculosDisponiveis("Carro");

        for(auto& p : pesquisa){
            QString itemTexto = p->getModelo() + " | " + QString::number(p->getAno()) + " | " + p->getCor();
            ui->entradaModelo->addItem(itemTexto); //Adiciona o item no combobox
        }
    }
    else if(ui->entradaTipo->currentText() == "Moto") {
        std::vector<Veiculo*> pesquisa = Gerenciador::getPinstance()->listarVeiculosDisponiveis("Moto");

        for(auto& p : pesquisa){
            QString itemTexto = p->getModelo() + " | " + QString::number(p->getAno()) + " | " + p->getCor();
            ui->entradaModelo->addItem(itemTexto);//Adiciona o item no combobox
        }
    }
}

//----------------------------------------------------

//Função que valida se o tipo de desconto é valido para o determinado cliente:
bool cadastrar_venda::validar_desconto(){

    //Dados coletados:
    QString entrada_desconto = ui->entradaDesconto->currentText();
    int tipo_cliente = cadastrar_venda::getTipoCliente();
    QString cpf_cnpj_cliente = ui->entradaCpf_Cnpj->displayText();

    //Caso de sem desconto:
    if(entrada_desconto == "Sem desconto"){
        ui->resposta_desconto->setText("Nenhum desconto aplicado!");
        ui->resposta_desconto->setStyleSheet("color: green;");
        return true;
    }

    //Verificações do cliente fidelidade:
    if(entrada_desconto == "Cliente Fidelidade"){
        if (Gerenciador::getPinstance()->buscarCliente(tipo_cliente, cpf_cnpj_cliente).getChavePrimaria() != -1){
            if(Gerenciador::getPinstance()->buscarCliente(tipo_cliente, cpf_cnpj_cliente).getQtdCompras() >= 1){
                ui->resposta_desconto->setText("Desconto aplicado!");
                ui->resposta_desconto->setStyleSheet("color: green;");
                return true;
            } else{

                ui->resposta_desconto->setText("Cliente não pode recerber esse desconto!");
                ui->resposta_desconto->setStyleSheet("color: red;");
                return false;
            }
        }else{
            ui->resposta_desconto->setText("Insira cliente válido");
            ui->resposta_desconto->setStyleSheet("color: red;");
            return false;
        }
    }

    //Promoção especial pode ser concedido sem verificação:
    if(entrada_desconto == "Promoção Especial"){
        ui->resposta_desconto->setText("Desconto aplicado!");
        ui->resposta_desconto->setStyleSheet("color: green;");
        return true;
    }

    //Verificações do vendas corporativas:
    if(entrada_desconto == "Vendas Corporativas"){
        if (Gerenciador::getPinstance()->buscarCliente(tipo_cliente, cpf_cnpj_cliente).getChavePrimaria() != -1){
            if(Gerenciador::getPinstance()->buscarCliente(tipo_cliente, cpf_cnpj_cliente).getQtdCompras() >= 2 && Gerenciador::getPinstance()->buscarCliente(tipo_cliente, cpf_cnpj_cliente).getTipo() == 1){
                ui->resposta_desconto->setText("Desconto aplicado!");
                ui->resposta_desconto->setStyleSheet("color: green;");
                return true;
            } else{

                ui->resposta_desconto->setText("Cliente não pode recerber esse desconto!");
                ui->resposta_desconto->setStyleSheet("color: red;");
                return false;
            }
        }else{
            ui->resposta_desconto->setText("Insira cliente válido");
            ui->resposta_desconto->setStyleSheet("color: red;");
            return false;
        }
    }

    return true; //Caso contrario
}

//----------------------------------------------------

//Função que cadastra a venda na base de dados:
void cadastrar_venda::cadastrar(){
    
    //Validações dos campos:
    if(!this->validar_cliente()) {
        QMessageBox::warning(this, "Erro no cadastro", "Dados do cliente são inválidos / inexistentes!");
        return;
    }

    if(!this->validar_desconto()) {
        QMessageBox::warning(this, "Erro no cadastro", "O desconto selecionado não pode ser conferido para essa venda!");
        return;
    }

    //Quebra a string do veiculo para usar nas consultas / inserção:
    QString texto_modelo = ui->entradaModelo->currentText().trimmed();
    QStringList campos_veiculo = texto_modelo.split('|');

    if(campos_veiculo.size() < 3) {
        QMessageBox::warning(this, "Erro", "O formato do modelo selecionado é inválido!");
        return;
    }

    //Busca o veiculo relacionado na base de dados:
    Veiculo* veiculo = Gerenciador::getPinstance()->buscarVeiculo(ui->entradaTipo->currentText(), campos_veiculo[0].trimmed(), campos_veiculo[2].trimmed(), campos_veiculo[1].trimmed().toInt());

    if(!veiculo) {
        QMessageBox::warning(this, "Erro", "Veículo não encontrado no estoque!");
        return;
    }

    //Verifica se a filial é valida:
    if(veiculo->getFilial() != ui->entradaFilial->currentText()){
        QMessageBox::warning(this, "Erro no cadastro", QString("O veiculo não pertence a filial selecionada! Pertence a filial de %1.").arg(veiculo->getFilial()));
        return;
    }

    //Salva a chave primaria dos 3 objetos relacionados:
    int chave_veiculo = veiculo->getChavePrimaria();
    Cliente cliente = Gerenciador::getPinstance()->buscarCliente(cadastrar_venda::getTipoCliente(), ui->entradaCpf_Cnpj->displayText());

    int chave_cliente = cliente.getChavePrimaria();
    int chave_vendedor = Gerenciador::getPinstance()->getChaveVendedorLogado();

    //Coleta os dados gerais da venda:
    QString forma_pagamento = ui->entradaPagamento->currentText();
    QString filial = ui->entradaFilial->currentText();
    QDate data = ui->entradaData->date();

    QString nome_cliente = cliente.getNome();
    QString cpf_cnpj_cliente = cliente.getCpfOuCnpj();
    QString nome_vendedor = Gerenciador::getPinstance()->getNomeVendedorLogado();

    //Realiza os calculos dos valores:
    auto veiculos = Gerenciador::getPinstance()->getVeiculosEstoque();
    if (chave_veiculo < 0 || chave_veiculo >= veiculos->size()) {
        QMessageBox::warning(this, "Erro", "Índice do veículo inválido!");
        return;
    }

    double valor_veiculo = veiculos->at(chave_veiculo)->getValor();
    QString tipo_desc = ui->entradaDesconto->currentText();

    Desconto desconto; //Cria o contexto do desconto

    //Seta o tipo de desconto (padrão strategy):
    SemDesconto* estrategia = new SemDesconto();
    desconto.setEstrategia(estrategia); //Por padrão

    if(tipo_desc == "Cliente Fidelidade"){
        ClienteFidelidade* estrategia = new ClienteFidelidade();
        desconto.setEstrategia(estrategia);
    }
    if(tipo_desc == "Promoção Especial"){
        PromocaoEspecial* estrategia = new PromocaoEspecial();
        desconto.setEstrategia(estrategia);
    }
    if(tipo_desc == "Vendas Corporativas"){
        VendasCorporativas* estrategia = new VendasCorporativas();
        desconto.setEstrategia(estrategia);
    }

    double valor_final = valor_veiculo;
    desconto.executarEstrategia(&valor_final);
    double valor_desconto = valor_veiculo - valor_final;
    double valor_entrada = valor_final * 0.2;

    //Resumo da venda e exibição da pergunta para confirmação:
    QString resumo;
    resumo += "═══════════════════════════════════════\n";
    resumo += "              RESUMO DA VENDA\n";
    resumo += "═══════════════════════════════════════\n";
    resumo += QString("Cliente:              %1\n").arg(nome_cliente);
    resumo += QString("CPF/CNPJ:             %1\n").arg(cpf_cnpj_cliente);
    resumo += QString("Tipo de Veículo:      %1\n").arg(ui->entradaTipo->currentText());
    resumo += QString("Modelo:               %1\n").arg(campos_veiculo[0].trimmed());
    resumo += QString("Ano:                  %1\n").arg(campos_veiculo[1].trimmed());
    resumo += QString("Cor:                  %1\n").arg(campos_veiculo[2].trimmed());
    resumo += QString("Forma de Pagamento:   %1\n").arg(forma_pagamento);
    resumo += QString("Filial:               %1\n").arg(filial);
    resumo += QString("Data:                 %1\n").arg(data.toString("dd/MM/yyyy"));
    resumo += "------------------------------------------------------------------\n";
    resumo += QString("Valor do Veículo:     R$ %1\n").arg(valor_veiculo, 0, 'f', 2);
    resumo += QString("Desconto Aplicado:    R$ %1\n").arg(valor_desconto, 0, 'f', 2);
    resumo += QString("Valor Final:          R$ %1\n").arg(valor_final, 0, 'f', 2);
    resumo += QString("Valor entrada (sugestão):    R$ %1\n").arg(valor_entrada, 0, 'f', 2);
    resumo += "------------------------------------------------------------------\n";
    resumo += QString("Vendedor:             %1\n").arg(nome_vendedor);
    resumo += "═══════════════════════════════════════\n";

    QMessageBox::StandardButton resposta = QMessageBox::question(this, "Confirmação de Venda", resumo + "\nDeseja confirmar a venda?", QMessageBox::Yes | QMessageBox::No);

    //Dependendo do retorno prossegue com a inserção:
    if (resposta == QMessageBox::Yes) {
        //Cria a venda, atualiza a chave das vendas e coloca na base de dados:
        Venda* venda = new Venda(chave_cliente, chave_vendedor, chave_veiculo, valor_desconto, filial, valor_final, valor_entrada, forma_pagamento, Gerenciador::getPinstance()->getChavePrimariaNovaPosicaoHistoricoVendas(), data);
        Gerenciador::getPinstance()->setChavePrimariaNovaPosicaoHistoricoVendas(Gerenciador::getPinstance()->getChavePrimariaNovaPosicaoHistoricoVendas() + 1);
        Gerenciador::getPinstance()->getHistoricoVendas()->push_back(venda);

        //Atualiza o vetor de vendas reordenando por data e atualiza a quantidade de compras no cliente e seta status do veiculo:
        std::sort(Gerenciador::getPinstance()->getHistoricoVendas()->begin(), Gerenciador::getPinstance()->getHistoricoVendas()->end(), this->compararVendasPorData);
        Cliente* cliente = Gerenciador::getPinstance()->getClientesCadastrados()->at(chave_cliente);
        cliente->setQtdCompras(cliente->getQtdCompras() + 1);
        Veiculo* veiculo = Gerenciador::getPinstance()->getVeiculosEstoque()->at(chave_veiculo);
        veiculo->setStatusDisponibilidade(false);

        //Limpa os campos:
        ui->entradaCpf_Cnpj->clear();
        ui->entradaDesconto->setCurrentIndex(0);
        ui->entradaDesconto->setCurrentIndex(0);
        this->construirComboModelo();
    }
}

//----------------------------------------------------

//Função auxiliar do sort de data:
bool cadastrar_venda::compararVendasPorData(Venda* a, Venda* b)
{
    return a->getData() > b->getData();
}
