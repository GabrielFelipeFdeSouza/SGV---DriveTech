# 🚗 **Projeto SGV DRIVE TECH**  

#### Projeto para a disciplina de *Programaçõa Orientada a Objetos - POCO4A*  
#### Professor Orientador: Profa. Dra. Tamara Angélica Baldo
#### Universidade Tecnológica Federal do Paraná (UTFPR) - Campus Apucarana  

---

## 👨‍🎓 **Alunos:**  
- **Gabriel Felipe Ferdinandi de Souza;**   
- **Thiago André Mattos Málaga;**  

---

## 📋 Informações:  
**SGV DRIVE TECH** é um software que integra funcionalidade de gerenciamento de clientes, estoque e vendas de uma consessionária de veiculos. É um estudo de caso para o trabalho final da referida disciplina para usar os principios da POO.
O sistema completo foi feito em C++ usando o QTCREATOR para interfaces gráficas e neste foi usado as folhas de estilo prórpria QSS.

---

## 🔧 Compilação:  
Instruções detalhadas de como compilar o programa estão nesta seção!

### Ambiente Linux (Apenas neste SO):
Para esse abiente de execução siga os passos abaixo:

1. Baixe o repositório SGV DRIVE TECH, [git clone https://github.com/GabrielFelipeFdeSouza/SGV---DriveTech](https://github.com/GabrielFelipeFdeSouza/SGV---DriveTech) ou já tenha os arquivos baixados;

2. Instale o **Qt Creator** e os componentes necessários do Qt e do compilador, se ainda não tiver:

   Execute o seguinte comando como administrador no terminal:
    ```
    sudo apt install qtcreator qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools cmake ninja-build build-essential
    ```

3. Após a instalação, abra o **Qt Creator** pelo menu do sistema ou executando no terminal:
    ```
    qtcreator
    ```

4. No Qt Creator, clique em **“Arquivo” → “Abrir Arquivo ou Projeto...”**  
e selecione o arquivo **CMakeLists.txt** que está dentro da pasta principal do projeto (onde o repositório foi clonado).

5. Ao abrir o projeto, o Qt Creator exibirá uma janela pedindo para **configurar o kit de compilação**.  
Selecione o kit que corresponde à sua instalação do Qt e clique em **Configurar Projeto**.

6. O Qt Creator criará automaticamente uma pasta de build e configurará o CMake.  
Caso queira verificar, vá até **“Projeto” → “Configurações de Build”**, onde é possível alterar opções do CMake e o gerador (por padrão, Ninja será usado se instalado).

7. Para **compilar o projeto**, clique no ícone **“Martelo” (Build Project)** na barra inferior ou pressione **Ctrl + B**.

8. Para **executar o aplicativo**, clique no ícone **“Executar (Play)”** ou pressione **Ctrl + R**.

9. O programa será aberto normalmente em uma janela gráfica, conforme o ambiente Qt configurado.

---

## 🛠️ Requisitos:  

### Ambiente Linux:
Nesse ambiente os requesitos são:

1. Bibliotecas do QtCreator, o compilador de C++, o CMake para auxiliar na complição e outras bibliotecas básicas que são instaladas pelo comando do *passo 2* da compilação.

2. Em geral é comum ter o QtCreator em versão gráfica para executar.

3. Monitor Full Hd (1920 * 1080) pelos menos para execução desse programa.

---

## 🎮 MAIS DETALHES:  
Para mais detalhes acesse o arquivo de details.md dessa pasta, há também mais informações na apresentação do software e em https://gg128.ddnsfree.com.
