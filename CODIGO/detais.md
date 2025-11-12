#Aquivo de detalhes da construção do trabalho final de POO:

A organização do projeto foi distruibuida em 2 partes, a parte do FrontEdn que além da UI tem também as funções que pré processam e verificam a validade dos dados obtidos. E a parte de BackEnd que é onde definitivamente os dados são processasdos e operam, junto aos arquivos e vetores bases.

Abaixo falaremos mais detalhadamente de cada arquivo CPP do projeto, suas funções mais importantes e as lógicas que as vezes não são tão bem explicadas no código:

|---------------------|
|      FRONT-END:     |
|---------------------|

%main (Arquivo):
Arquivo principal que inicia a aplicação (QApplication). É onde o Gerenciador (Singleton) é instanciado pela primeira vez e a tela de Login é chamada. Também carrega o arquivo de estilo (QSS) para todo o programa.

%login (Arquivo):
Só contém a função que realiza o login, checando os campos com o gerenciador e dando os avisos de erros respectivos.

%principal (Arquivo):
Apenas funções para criação, congelamento e retrocesso das telas da aplicação. Serve como o "Menu Principal" que chama as outras janelas (Clientes, Estoque, Vendas).

%Cadastrar_venda (Arquivo):
Nesse arquivo se encontra a lógica para cadastrar as vendas na base de dados.
Há as funções que validam parte da venda, uma para verificar se o cliente é valido e outra para verificar se o desconto aplicado é valido e outra para ver se a filial bate com a do veiculo.
Há ainda uma função que pega todos os veiculos válidos e disponíveis e coloca no combobox respectivo.
E por fim a mais importante é a função de cadastro em si da venda na base de dados (chamando o Gerenciador).

%cadlist_cliente (Arquivo):
Nesse listamos os clientes com um elemento de tabela. Além de filtrar os dados de entrada nos campos para cadastro de um novo cliente e efetivamente adicionar na base de dados (chamando o Gerenciador).

%listar_estoque (Arquivo):
Arquivo simples, onde há apenas as funções relacionadas a tabela de listagem de estoque.
Aqui alguns filtros são ultilizados como parametro para chamar o Gerenciador.

%listar_vendas (Arquivo):
Bem similar ao arquivo de cima, apenas lista as vendas, mas sem filtros nesse caso.

|---------------------|
|      BACK-END:      |
|---------------------|

%gerenciador (Arquivo):
O cérebro de todo o sistema (Padrão Singleton). É o único arquivo que gerencia os vetores de dados (clientes, vendas, estoque, vendedores). É ele quem faz a lógica de ler e salvar os arquivos .csv na inicialização e no fechamento. Quase todas as telas do Front-End chamam ele para buscar, salvar ou validar dados.

%desconto (Arquivo):
Arquivo que implementa o Padrão de Projeto Strategy. Contém a lógica para aplicar diferentes tipos de desconto (ClienteFidelidade, PromocaoEspecial, etc) sobre um valor, sem que a tela de Venda precise saber como o cálculo é feito.

%veiculo (Arquivo):
Classe PAI (Herança) que define o que todo veículo tem (valor, modelo, ano, cor, filial, status).

%carro (Arquivo):
Classe FILHA que herda de Veiculo. Praticamente só chama o construtor do pai e define o `getTipo()` como "Carro".

%moto (Arquivo):
Classe FILHA que herda de Veiculo. Bem similar ao `carro.cpp`, mas define o `getTipo()` como "Moto".

%cliente (Arquivo):
Classe que representa o modelo do Cliente. Serve apenas para guardar os dados de um cliente (nome, cpf, tipo, etc) e ter os métodos get/set (Encapsulamento).

%vendedor (Arquivo):
Classe que representa o modelo do Vendedor. Serve apenas para guardar os dados (nome, login, senha) e ter os métodos get/set (Encapsulamento).

%venda (Arquivo):
Classe que representa o modelo da Venda. Serve para guardar todas as informações de uma venda (chaves do cliente, vendedor, veiculo, valor, data, etc) e ter os métodos get/set (Encapsulamento).