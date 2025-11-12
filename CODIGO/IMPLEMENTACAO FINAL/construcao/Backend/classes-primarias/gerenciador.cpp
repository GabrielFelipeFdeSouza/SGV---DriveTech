//Dependecias:
#include "gerenciador.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QMessageBox>

//
//****************************************************************************************************
//                           Implementação dos métodos da classe GERENCIADOR:
//****************************************************************************************************
//

//---------------------------------------
//        Construtor e destrutor:
//---------------------------------------

Gerenciador::Gerenciador(){
    qDebug() << "[GERENCIADOR]: INICIANDO O APP";

    //Chamando a leitura dos arquivos:
    if(!lerArqVendedoresCadastrados()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }

    if(!lerArqClientesCadastrados()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }

    if(!lerArqHistoricoVendas()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }

    if(!lerArqVeiculoEstoque()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }
}

//----------------------------------------------------

Gerenciador::~Gerenciador(){
    if(!salvarArqClientesCadastrados()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }

    if(!salvarArqHistoricoVendas()){
        qDebug() << "[GERENCIADOR]: FINALIZANDO O APP COM ERRO";
        std::exit(EXIT_FAILURE); //Fecha o app
    }

    qDebug() << "[GERENCIADOR]: FINALIZANDO O APP SEM ERRO";
}

Gerenciador* Gerenciador::getPinstance(){
    if(Gerenciador::p_instace == nullptr){
        p_instace = new Gerenciador();
    } //Verifica se a instancia já foi realizada, se não instancia
    return p_instace;
}

//---------------------------------------
// Geters e seters:
//---------------------------------------

int Gerenciador::getTempoLogado(){
    return this->tempo_logado;
}

int Gerenciador::getTentativasLogin(){
    return this->tentativas_login;
}

int Gerenciador::getChaveVendedorLogado(){
    return this->chave_primaria_vendedor_logado;
}

int Gerenciador::getChavePrimariaNovaPosicaoVeiculosEstoque(){
    return this->chave_primaria_nova_posicao_veiculos_estoque;
}

int Gerenciador::getChavePrimariaNovaPosicaoHistoricoVendas(){
    return this->chave_primaria_nova_posicao_historico_vendas;
}

int Gerenciador::getChavePrimariaNovaPosicaoClientesCadastrados(){
    return this->chave_primaria_nova_posicao_clientes_cadastrados;
}

int Gerenciador::getChavePrimariaNovaPosicaoVendedoresCadastrados(){
    return this->chave_primaria_nova_posicao_vendedores_cadastrados;
}

QString Gerenciador::getArqVeiculoEstoque(){
    return this->arq_veiculos_estoque;
}

QString Gerenciador::getArqHistoricoVendas(){
    return this->arq_historico_venda;
}

QString Gerenciador::getArqClientesCadastrados(){
    return this->arq_clientes_cadastrados;
}

QString Gerenciador::getArqVendedoresCadastrados(){
    return this->arq_vendedores_cadastrados;
}

void Gerenciador::setTempoLogado(int tempo_logado){
    this->tempo_logado = tempo_logado;
}

void Gerenciador::setTentativasLogin(int tentativas_login){
    this->tentativas_login = tentativas_login;
}

void Gerenciador::setChaveVendedorLogado(int chave_primaria_vendedor_logado){
    this->chave_primaria_vendedor_logado = chave_primaria_vendedor_logado;
}

void Gerenciador::setChavePrimariaNovaPosicaoVeiculosEstoque(int chave_primaria_nova_posicao_veiculos_estoque){
    this->chave_primaria_nova_posicao_veiculos_estoque = chave_primaria_nova_posicao_veiculos_estoque;
}

void Gerenciador::setChavePrimariaNovaPosicaoHistoricoVendas(int chave_primaria_nova_posicao_historico_vendas){
    this->chave_primaria_nova_posicao_historico_vendas = chave_primaria_nova_posicao_historico_vendas;
}

void Gerenciador::setChavePrimariaNovaPosicaoClientesCadastrados(int chave_primaria_nova_posicao_clientes_cadastrados){
    this->chave_primaria_nova_posicao_clientes_cadastrados = chave_primaria_nova_posicao_clientes_cadastrados;
}

void Gerenciador::setChavePrimariaNovaPosicaoVendedoresCadastrados(int chave_primaria_nova_posicao_vendedores_cadastrados){
    this->chave_primaria_nova_posicao_vendedores_cadastrados = chave_primaria_nova_posicao_vendedores_cadastrados;
}

std::vector<Veiculo*>* Gerenciador::getVeiculosEstoque() {
    return &this->veiculos_estoque;
}

std::vector<Venda*>* Gerenciador::getHistoricoVendas() {
    return &this->historico_vendas;
}

std::vector<Cliente*>* Gerenciador::getClientesCadastrados() {
    return &this->clientes_cadastrados;
}

std::vector<Vendedor*>* Gerenciador::getVendedoresCadastrados() {
    return &this->vendedores_cadastrados;
}

//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                         Métodos especiais:
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//

//---------------------------------------
// veiculos_estoque:
//---------------------------------------

bool Gerenciador::lerArqVeiculoEstoque(){
    try {
        QFile arquivo(this->getArqVeiculoEstoque()); //Cria um objeto arquivo do qt

        //Tenta abrir o arquivo:
        qDebug() << "[GERENCIADOR]: Tentando abrir e ler o Arquivo de Estoque CSV";
        if (!arquivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para leitura:" << arquivo.errorString();
            return false;
        }

        QTextStream entrada(&arquivo); //Le todo o texto do arquivo
        this->getVeiculosEstoque()->clear(); //Zera o vetor para uso

        bool primeiraLinha = true; //Usado para pular o cabeçalho
        int nomeacao_chaves = 0; //Usado para distribuir as chaves primarias do estoque

        //Le linha a linha e vai criando um novo item no vetor:
        while (!entrada.atEnd()) {
            QString linha = entrada.readLine().trimmed(); //Le a linha

            //Pula o cabeçalho:
            if (primeiraLinha) {
                primeiraLinha = false;
                continue;
            }

            //Verifica se a linha está vazia:
            if(linha.isEmpty()){
                qWarning() << "[GERENCIADOR]: Linha vazia no CSV de estoque:" << linha;
                continue;
            }

            QStringList campos = linha.split(','); //Quebra a linha em campos separados pelas virgulas

            //Verifica se ha campos invalidos:
            if (campos.size() != 5) {
                qWarning() << "[GERENCIADOR]: Linha inválida no CSV de estoque:" << linha;
                continue;
            }

            QString tipo  = campos[0].trimmed();
            QString modelo = campos[1].trimmed();
            QString ano = campos[2].trimmed();
            QString valor = campos[3].trimmed();
            QString cor = campos[4].trimmed();

            //Verifica se o registro já existe no vetor, evita duplicidades:
            if(this->buscarVeiculo(tipo, modelo, cor, ano.toInt()) != nullptr){
                qWarning() << "[GERENCIADOR]: Linha duplicada no CSV de estoque:" << linha;
                continue;
            }

            QString filial;

            if(nomeacao_chaves <= 99){
                filial = "Londrina";
            } else if(nomeacao_chaves > 99 && nomeacao_chaves <= 199){
                filial = "Maringa";
            } else{
                filial = "Curitiba";
            }

            //Dependendo do tipo constroi o objeto:
            if(tipo == "Carro"){
                Carro* carro = new Carro(valor.toDouble() * 1000, modelo, ano.toInt(), cor, nomeacao_chaves, filial); // X100 para arrumar o valor
                carro->setStatusDisponibilidade(this->buscarDisponibilidadeVeiculo(nomeacao_chaves));
                //Adiciona o novo veiculo no nosso vetor base:
                this->getVeiculosEstoque()->push_back(carro);
            } else{
                Moto* moto = new Moto(valor.toDouble() * 1000, modelo, ano.toInt(), cor, nomeacao_chaves, filial); // X100 para arrumar o valor
                moto->setStatusDisponibilidade(this->buscarDisponibilidadeVeiculo(nomeacao_chaves));
                //Adiciona o novo veiculo no nosso vetor base:
                this->getVeiculosEstoque()->push_back(moto);
            }

            nomeacao_chaves++; //Incremento nas chaves primarias
        }

        arquivo.close(); //Fecha o arquivo
        qDebug() << "[GERENCIADOR]: Arquivo de estoque carregado com sucesso. " << nomeacao_chaves << " veiculos localizados no arquivo." ;
        this->setChavePrimariaNovaPosicaoVeiculosEstoque(nomeacao_chaves);
        return true;
    }

    //Tratamentos:
    catch (const std::exception &e) {
        qWarning() << "[GERENCIADOR]: Erro ao ler o arquivo de estoque:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao ler o arquivo de estoque.";
        return false;
    }
}

//----------------------------------------------------

Veiculo* Gerenciador::buscarVeiculo(QString tipo_veiculo_busca, QString modelo_veiculo_busca, QString cor_veiculo_busca, int ano_veiculo_busca) {
    try {
        for (auto& v : *this->getVeiculosEstoque()) {
            if (!v) {
                throw std::runtime_error("[GERENCIADOR]: Veículo nulo encontrado no vetor de estoque.");
            }

            if (v->getTipo() == tipo_veiculo_busca && v->getModelo() == modelo_veiculo_busca && v->getAno() == ano_veiculo_busca && v->getCor() == cor_veiculo_busca){
                return v;
            }
        }

        qWarning() << "[GERENCIADOR]: Veículo não encontrado.";
        return nullptr; //Retorna nulo ao não encontrar
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao buscar veículo:" << e.what();
        return nullptr; //Retorna nulo ao caso de erro
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao buscar veículo.";
        return nullptr; //Retorna nulo ao caso de erro
    }
}

//----------------------------------------------------

Veiculo* Gerenciador::buscarVeiculo(int chave_primaria) {
    try {
        for (auto& v : *this->getVeiculosEstoque()) {
            if (!v) {
                throw std::runtime_error("[GERENCIADOR]: Veículo nulo encontrado no vetor de estoque.");
            }

            if (v->getChavePrimaria() == chave_primaria){
                return v;
            }
        }

        qWarning() << "[GERENCIADOR]: Veículo não encontrado.";
        return nullptr; //Retorna nulo ao não encontrar
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao buscar veículo:" << e.what();
        return nullptr; //Retorna nulo ao caso de erro
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao buscar veículo.";
        return nullptr; //Retorna nulo ao caso de erro
    }
}

//----------------------------------------------------

std::vector<Veiculo*> Gerenciador::listarEstoqueComFiltros(QString tipo_veiculo_filtro, QString modelo_veiculo_filtro, QString filial) {
    std::vector<Veiculo*> filtrados;

    for (auto& v : *this->getVeiculosEstoque()) {
        if (!v) {
            qWarning() << "[GERENCIADOR]: Veículo nulo encontrado, ignorando registro.";
            continue;
        }

        //Ignora maiúsculas/minúsculas e permite busca parcial:
        bool tipo_ok = (tipo_veiculo_filtro == "Todos" || v->getTipo() == tipo_veiculo_filtro);

        bool modelo_ok = (modelo_veiculo_filtro.isEmpty() || v->getModelo().toLower().contains(modelo_veiculo_filtro.toLower()));

        bool filial_ok = (filial == "Todas" || v->getFilial() == filial);

        if (tipo_ok && modelo_ok && filial_ok)
            filtrados.push_back(v);
    }

    return filtrados;
}

//----------------------------------------------------

std::vector<Veiculo*> Gerenciador::listarVeiculosDisponiveis(QString tipo_veiculo_filtro) {
    std::vector<Veiculo*> filtrados;

    for (auto& v : *this->getVeiculosEstoque()) {
        if (!v) {
            qWarning() << "[GERENCIADOR]: Veiculo nulo encontrado, ignorando registro.";
            continue;
        }

        //Filtro de tipo (aceita "Todos")
        bool tipo_ok = (v->getTipo() == tipo_veiculo_filtro);

        //Filtro de disponibilidade
        bool disponivel_ok = false; //Por padrão
        if(v->getStatusDisponibilidade()){
            disponivel_ok= true;
        }

        if (tipo_ok && disponivel_ok)
            filtrados.push_back(v);
    }

    return filtrados;
}


//---------------------------------------
// historico_vendas:
//---------------------------------------

bool Gerenciador::lerArqHistoricoVendas(){
    try {
        QFile arquivo(this->getArqHistoricoVendas()); //Cria um objeto arquivo do qt

        //Tenta abrir o arquivo:
        qDebug() << "[GERENCIADOR]: Tentando abrir e ler o Arquivo de Vendas CSV";
        if (!arquivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para leitura:" << arquivo.errorString();
            return false;
        }

        QTextStream entrada(&arquivo); //Le todo o texto do arquivo
        this->getHistoricoVendas()->clear(); //Zera o vetor para uso

        bool primeiraLinha = true; //Usado para pular o cabeçalho
        int nomeacao_chaves = 0; //Usado para distribuir as chaves primarias das vendas

        //Le linha a linha e vai criando um novo item no vetor:
        while (!entrada.atEnd()) {
            QString linha = entrada.readLine().trimmed(); //Le a linha

            //Pula o cabeçalho:
            if (primeiraLinha) {
                primeiraLinha = false;
                continue;
            }

            //Verifica se a linha está vazia:
            if(linha.isEmpty()){
                qWarning() << "[GERENCIADOR]: Linha vazia no CSV de vendas:" << linha;
                continue;
            }

            QStringList campos = linha.split(','); //Quebra a linha em campos separados pelas virgulas

            //Verifica se ha campos invalidos:
            if (campos.size() != 9) {
                qWarning() << "[GERENCIADOR]: Linha inválida no CSV de vendas:" << linha;
                continue;
            }

            QDate data = QDate::fromString(campos[0].trimmed(), "dd/MM/yyyy");
            int chaveCliente= campos[1].trimmed().toInt();
            int chaveVendedor= campos[2].trimmed().toInt();
            int chaveVeiculo= campos[3].trimmed().toInt();
            QString formaPagamento = campos[4].trimmed();
            QString filial = campos[5].trimmed();
            double desconto = campos[6].trimmed().toDouble();
            double valorFinal = campos[7].trimmed().toDouble();
            double valor_entrada = campos[8].trimmed().toDouble();

            Venda* venda = new Venda(chaveCliente, chaveVendedor, chaveVeiculo, desconto, filial, valorFinal, valor_entrada, formaPagamento, nomeacao_chaves, data); //Cria um novo objeto de clientes

            //Adiciona a nova venda no nosso vetor base:
            this->getHistoricoVendas()->push_back(venda);
            nomeacao_chaves++; //Incremento nas chaves primarias
        }

        arquivo.close(); //Fecha o arquivo
        qDebug() << "[GERENCIADOR]: Arquivo de vendas carregado com sucesso. " << nomeacao_chaves << " vendas localizados no arquivo." ;
        this->setChavePrimariaNovaPosicaoHistoricoVendas(nomeacao_chaves); //Seta a posição livre de chaves
        return true;
    }

    //Tratamentos:
    catch (const std::exception &e) {
        qWarning() << "[GERENCIADOR]: Erro ao ler o arquivo de clientes:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao ler o arquivo de clientes.";
        return false;
    }
}

//----------------------------------------------------

bool Gerenciador::salvarArqHistoricoVendas() {
    try {
        QFile arquivo(this->getArqHistoricoVendas()); // Cria um objeto de arquivo com o caminho do histórico

        // ===== Abertura do arquivo =====
        qDebug() << "[GERENCIADOR]: Tentando abrir e salvar o Arquivo de Histórico de Vendas CSV";
        if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para escrita:" << arquivo.errorString();
            return false;
        }

        QTextStream saida(&arquivo);
        int vendasSalvas = 0;

        // ===== Cabeçalho =====
        saida << "DataVenda,chaveCliente,chaveVendedor,chaveVeiculo,FormaPagamento,Filial,Desconto,ValorFinal,ValorEntrada\n";

        // ===== Escrita de todas as vendas =====
        for (auto& v : *(this->getHistoricoVendas())) {
            // Evita erros de ponteiro nulo
            if (v == nullptr) {
                qWarning() << "[GERENCIADOR]: Venda nula encontrada ao salvar, pulando registro.";
                continue;
            }

            // Escreve os campos conforme o cabeçalho
            saida << v->getData().toString("dd/MM/yyyy") << ","
                  << v->getChavePrimariaCliente() << ","
                  << v->getChavePrimariaVendedor() << ","
                  << v->getChavePrimariaVeiculo() << ","
                  << v->getFormaPagamento() << ","
                  << v->getFilial() << ","
                  << QString::number(v->getDesconto()) << ","
                  << QString::number(v->getValorFinal()) << ","
                  << QString::number(v->getValorEntrada())
                  << "\n";

            vendasSalvas++;
        }

        // ===== Finalização =====
        arquivo.close();
        qDebug() << "[GERENCIADOR]: Arquivo de histórico de vendas salvo com sucesso." << vendasSalvas << "vendas salvas no arquivo.";
        return true;
    }

    // ===== Tratamento de exceções =====
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao salvar o arquivo de histórico de vendas:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao salvar o arquivo de histórico de vendas.";
        return false;
    }
}

//----------------------------------------------------

std::vector<Venda> Gerenciador::litarVendasOrdenadas(){
    std::vector<Venda> copia;
    copia.reserve(this->getHistoricoVendas()->size());
    for (Venda* v : *this->getHistoricoVendas()) {
        if (v)
            copia.push_back(*v); // copia o objeto apontado
    }
    return copia;
}

//----------------------------------------------------

bool Gerenciador::buscarDisponibilidadeVeiculo(int chave_veiculo_procura){
    //Verifica se o veiculo está no vetor de vendas, se sim retorna falso:

    for(auto& v : *this->getHistoricoVendas()){
        if(v->getChavePrimariaVeiculo() == chave_veiculo_procura){
            return false;
        }
    }

    return true;
}

//---------------------------------------
// clientes_cadastrados:
//---------------------------------------

bool Gerenciador::lerArqClientesCadastrados(){
    try {
        QFile arquivo(this->getArqClientesCadastrados()); //Cria um objeto arquivo do qt

        //Tenta abrir o arquivo:
        qDebug() << "[GERENCIADOR]: Tentando abrir e ler o Arquivo de Clientes CSV";
        if (!arquivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para leitura:" << arquivo.errorString();
            return false;
        }

        QTextStream entrada(&arquivo); //Le todo o texto do arquivo
        this->getClientesCadastrados()->clear(); //Zera o vetor para uso

        bool primeiraLinha = true; //Usado para pular o cabeçalho
        int nomeacao_chaves = 0; //Usado para distribuir as chaves primarias dos clientes

        //Le linha a linha e vai criando um novo item no vetor:
        while (!entrada.atEnd()) {
            QString linha = entrada.readLine().trimmed(); //Le a linha

            //Pula o cabeçalho:
            if (primeiraLinha) {
                primeiraLinha = false;
                continue;
            }

            //Verifica se a linha está vazia:
            if(linha.isEmpty()){
                qWarning() << "[GERENCIADOR]: Linha vazia no CSV de clientes:" << linha;
                continue;
            }

            QStringList campos = linha.split(','); //Quebra a linha em campos separados pelas virgulas

            //Verifica se ha campos invalidos:
            if (campos.size() != 4) {
                qWarning() << "[GERENCIADOR]: Linha inválida no CSV de clientes:" << linha;
                continue;
            }

            QString nome  = campos[0].trimmed();
            QString tipo = campos[1].trimmed();
            QString cpf_cnpj = campos[2].trimmed();
            QString qtd_compras = campos[3].trimmed();

            Cliente* cliente = new Cliente(nome, cpf_cnpj, tipo.toInt(), qtd_compras.toInt(), nomeacao_chaves); //Cria um novo objeto de clientes

            //Adiciona o novo cliente no nosso vetor base:
            this->getClientesCadastrados()->push_back(cliente);
            nomeacao_chaves++; //Incremento nas chaves primarias
        }

        arquivo.close(); //Fecha o arquivo
        qDebug() << "[GERENCIADOR]: Arquivo de clientes carregado com sucesso. " << nomeacao_chaves << " clientes localizados no arquivo." ;
        this->setChavePrimariaNovaPosicaoClientesCadastrados(nomeacao_chaves);
        return true;
    }

    //Tratamentos:
    catch (const std::exception &e) {
        qWarning() << "[GERENCIADOR]: Erro ao ler o arquivo de clientes:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao ler o arquivo de clientes.";
        return false;
    }
}

//----------------------------------------------------

bool Gerenciador::salvarArqClientesCadastrados(){
    try {
        QFile arquivo(this->getArqClientesCadastrados()); //Cria um objeto arquivo do qt

        //Tenta abrir o arquivo para escrita:
        qDebug() << "[GERENCIADOR]: Tentando abrir e salvar o Arquivo de Clientes CSV";
        if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            // QIODevice::Truncate garante que o arquivo antigo seja sobrescrito
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para escrita:" << arquivo.errorString();
            return false;
        }

        QTextStream saida(&arquivo); //Cria um stream de saída para escrita total
        int clientesSalvos = 0; //Contador para o log

        //Escreve o cabeçalho original do arquivo:
        saida << "Nome,Tipo,Cpf_cnpj,Qtd_compras\n";

        //Salva todos os clientes do vetor de clientes:
        for (auto& c : *(this->getClientesCadastrados())) {

            //Verifica erro de ponteiro nulo no vetor:
            if(c == nullptr){
                qWarning() << "[GERENCIADOR]: Cliente nulo encontrado ao salvar, pulando.";
                continue;
            }

            //Escreve os campos na ordem do cabeçalho:
            saida << c->getNome() << "," << c->getTipo() << "," << c->getCpfOuCnpj() << "," << c->getQtdCompras() << "\n";
            clientesSalvos++; //Incrementa o contador
        }

        arquivo.close(); //Fecha o arquivo
        qDebug() << "[GERENCIADOR]: Arquivo de clientes salvo com sucesso. " << clientesSalvos << " clientes salvos no arquivo.";
        return true;
    }

    //Tratamentos:
    catch (const std::exception &e) {
        qWarning() << "[GERENCIADOR]: Erro ao salvar o arquivo de clientes:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao salvar o arquivo de clientes.";
        return false;
    }
}

//----------------------------------------------------

bool Gerenciador::cadastrarNovoCliente(Cliente* novo_cliente) {
    if (!novo_cliente) {
        qWarning() << "[GERENCIADOR]: Tentativa de cadastrar cliente nulo.";
        return false;
    }

    try {
        this->getClientesCadastrados()->push_back(novo_cliente);
        qDebug() << "[GERENCIADOR]: Novo cliente cadastrado com sucesso:" << novo_cliente->getNome() << "(" << novo_cliente->getCpfOuCnpj() << ")";
        return true;
    }
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao cadastrar novo cliente:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao cadastrar novo cliente.";
        return false;
    }
}

//----------------------------------------------------

std::vector<Cliente> Gerenciador::listarClientes() {
    std::vector<Cliente> lista_clientes; //Retorno da lista

    try {
        //Garante que o vetor interno existe:
        if (! this->getClientesCadastrados()) {
            throw std::runtime_error("Vetor de clientes não inicializado.");
        }

        //Percorre todos os clientes cadastrados:
        for (auto& c : *(this->getClientesCadastrados())) {
            if (!c) {
                qWarning() << "[GERENCIADOR]: Cliente nulo encontrado, ignorando registro.";
                continue;
            }

            //Cria uma cópia do objeto Cliente e adiciona ao vetor de retorno:
            lista_clientes.push_back(*c);
        }
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao listar clientes:" << e.what();
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao listar clientes.";
    }

    return lista_clientes;
}

//----------------------------------------------------

Cliente Gerenciador::buscarCliente(int tipo, const QString cpf_ou_cnpj) {
    try {
        for (auto& c : (*this->getClientesCadastrados())) {
            if (!c) {
                throw std::runtime_error("[GERENCIADOR]: Cliente nulo encontrado no vetor.");
            }

            if (c->getTipo() == tipo && c->getCpfOuCnpj() == cpf_ou_cnpj) {
                return *c; //Retorna uma cópia do cliente encontrado
            }
        }

        //Se não encontrou, retorna um cliente vazio:
        qWarning() << "[GERENCIADOR]: Cliente não encontrado.";
        return Cliente("", "", -1, -1, -1);
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao buscar cliente:" << e.what();
        return Cliente("", "", -1, -1, -1); //Retorna um cliente vazio em caso de erro
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao buscar cliente.";
        return Cliente("", "", -1, -1, -1); //Retorna um cliente vazio em caso de erro
    }
}

//----------------------------------------------------

Cliente Gerenciador::buscarCliente(int chave_primaria_cliente){
    try {
        for (auto& c : (*this->getClientesCadastrados())) {
            if (!c) {
                throw std::runtime_error("[GERENCIADOR]: Cliente nulo encontrado no vetor.");
            }

            if (c->getChavePrimaria() == chave_primaria_cliente) {
                return *c; //Retorna uma cópia do cliente encontrado
            }
        }

        //Se não encontrou, retorna um cliente vazio:
        qWarning() << "[GERENCIADOR]: Cliente não encontrado.";
        return Cliente("", "", -1, -1, -1);
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao buscar cliente:" << e.what();
        return Cliente("", "", -1, -1, -1); //Retorna um cliente vazio em caso de erro
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao buscar cliente.";
        return Cliente("", "", -1, -1, -1); //Retorna um cliente vazio em caso de erro
    }
}

//---------------------------------------
// vendedores_cadastrados:
//---------------------------------------

bool Gerenciador::lerArqVendedoresCadastrados() {
    try {
        QFile arquivo(this->getArqVendedoresCadastrados()); //Cria um objeto arquivo do qt

        //Tenta abrir o arquivo:
        qDebug() << "[GERENCIADOR]: Tentando abrir e ler o Arquivo de Vendedores CSV";
        if (!arquivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "[GERENCIADOR]: Não foi possível abrir o arquivo para leitura:" << arquivo.errorString();
            return false;
        }

        QTextStream entrada(&arquivo); //Le todo o texto do arquivo
        this->getVendedoresCadastrados()->clear(); //Zera o vetor para uso

        bool primeiraLinha = true; //Usado para pular o cabeçalho
        int nomeacao_chaves = 0; //Usado para distribuir as chaves primarias dos vendedores

        //Le linha a linha e vai criando um novo item no vetor:
        while (!entrada.atEnd()) {
            QString linha = entrada.readLine().trimmed(); //Le a linha

            //Pula o cabeçalho:
            if (primeiraLinha) {
                primeiraLinha = false;
                continue;
            }

            //Verifica se a linha está vazia:
            if(linha.isEmpty()){
                qWarning() << "[GERENCIADOR]: Linha vazia no CSV de vendedores:" << linha;
                continue;
            }

            QStringList campos = linha.split(','); //Quebra a linha em campos separados pelas virgulas

            //Verifica se ha campos invalidos:
            if (campos.size() != 3) {
                qWarning() << "[GERENCIADOR]: Linha inválida no CSV de vendedores:" << linha;
                continue;
            }

            QString nome  = campos[0].trimmed();
            QString login = campos[1].trimmed();
            QString senha = campos[2].trimmed();

            Vendedor* vendedor = new Vendedor(nome, login, senha, nomeacao_chaves); //Cria um novo objeto de vendedor

            //Adiciona o novo vendedor no nosso vetor base:
            this->getVendedoresCadastrados()->push_back(vendedor);
            nomeacao_chaves++; //Incremento nas chaves primarias
        }

        arquivo.close(); //Fecha o arquivo
        qDebug() << "[GERENCIADOR]: Arquivo de vendedores carregado com sucesso. " << nomeacao_chaves << " vendedores localizados no arquivo." ;
        this->setChavePrimariaNovaPosicaoVendedoresCadastrados(nomeacao_chaves);
        return true;
    }

    //Tratamentos:
    catch (const std::exception &e) {
        qWarning() << "[GERENCIADOR]: Erro ao ler o arquivo de vendedores:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido ao ler o arquivo de vendedores.";
        return false;
    }
}

//----------------------------------------------------

QString Gerenciador::getNomeVendedorLogado() {
    return this->getVendedoresCadastrados()->at(chave_primaria_vendedor_logado)->getNome();
}

//----------------------------------------------------

bool Gerenciador::fazerLogin(const QString login, const QString senha) {

    try {
        for (auto& v : (*this->getVendedoresCadastrados())) {
            if (!v) {
                throw std::runtime_error("[GERENCIADOR]: Vendedor nulo encontrado no vetor.");
            }

            if (v->getLogin() == login && v->getSenha() == senha) {
                this->chave_primaria_vendedor_logado = v->getChavePrimaria(); //Atualiza a chave primaria do vendedor logado do gerenciador
                return true;
            }
        }

        return false; //Nenhum vendedor encontrado com login/senha correspondente
    }

    //Tratamentos:
    catch (const std::exception& e) {
        qWarning() << "[GERENCIADOR]: Erro ao tentar fazer login:" << e.what();
        return false;
    }
    catch (...) {
        qWarning() << "[GERENCIADOR]: Erro desconhecido durante o login.";
        return false;
    }
}
