#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <new>

using namespace std;

typedef struct Nodo{
    char palavra[31];
    int cont;
    struct Nodo *prox;
} Lista;

typedef struct{
    char palavra[31];
    int cont;
} Registro;

bool lerColunas(string, Lista* &);
void insereOrdenado(Lista* &, string);
void exibelista(Lista*);
string pedeNomeArquivo(string);
bool salvarBinario(string, Lista*);
void destroiLista(Lista* &);
bool exibeBinario(string);
int mostrarInterface();

int main()
{
    int opcao;
    Lista *umaLista = NULL;
    string nomeArq, nomeBin;

    do{
        system("cls");
        cout << "--- Inicializacao do programa ---" << endl;
        opcao = mostrarInterface();

        switch(opcao){
            case 1:
                system("cls");
                cout << "--- Ler arquivo ---" << endl;
                destroiLista(umaLista);
                nomeArq = pedeNomeArquivo("Nome do arquivo texto (ex: textoCols.txt): ");
                while(!lerColunas(nomeArq, umaLista)){
                    cout << "Nao foi possivel abrir \"" << nomeArq << "\". Tente novamente." << endl;
                    nomeArq = pedeNomeArquivo("Nome do arquivo texto (ex: textoCols.txt): ");
                }

                cout << endl << "Lista gerada a partir de " << nomeArq << " lida com sucesso!" << endl;
                system("pause");
                break;
            case 2:
                system("cls");
                cout << "--- Exibir lista ---" << endl;
                if(umaLista == NULL)
                    cout << endl << "Lista vazia! Leia um arquivo primeiro (opcao 1)." << endl;
                else{
                    cout << endl << "Lista gerada a partir de " << nomeArq << ":";
                    exibelista(umaLista);
                }
                system("pause");
                break;

            case 3:
                system("cls");
                cout << "--- Salvar lista em arquivo binario ---" << endl;
                if(umaLista == NULL){
                    cout << endl << "Lista vazia! Leia um arquivo primeiro (opcao 1)." << endl;
                    system("pause");
                    break;
                }
                nomeBin = pedeNomeArquivo("Nome do arquivo binario a ser gerado (ex: lista.bin): ");
                while(nomeBin == nomeArq or !salvarBinario(nomeBin, umaLista)){
                    cout << "Nome invalido ou arquivo nao pode ser criado. Tente novamente." << endl;
                    nomeBin = pedeNomeArquivo("Nome do arquivo binario a ser gerado (ex: lista.bin): ");
                }
                cout << "Lista salva em " << nomeBin << "." << endl;
                system("pause");
                break;

            case 4:
                system("cls");
                cout << "--- Exibir arquivo binario ---" << endl;
                if(nomeBin.empty())
                    nomeBin = pedeNomeArquivo("Nome do arquivo binario a ser lido (ex: lista.bin): ");
                if(!exibeBinario(nomeBin)){
                    cout << "Nao foi possivel abrir \"" << nomeBin << "\"." << endl;
                    nomeBin.clear();
                }
                system("pause");
                break;

            case 5:
                system("cls");
                destroiLista(umaLista);
                cout << "Lista destruida da memoria." << endl;
                system("pause");
                break;

            case 6:
                destroiLista(umaLista);
                cout << "Lista destruida da memoria." << endl;
                cout << "Programa encerrado, ate mais!" << endl;
                system("pause");
                break;
            default:
                cout << "Opcao invalida! Digite um numero de 1 a 6." << endl;
                system("pause");
                break;
        }
    }while(opcao != 6);
    return 0;
}

int mostrarInterface(){
    string entrada;
    cout << "1. Ler arquivo" << endl;
    cout << "2. Exibir lista" << endl;
    cout << "3. Salvar lista no arquivo binario" << endl;
    cout << "4. Exibir arquivo binario" << endl;
    cout << "5. Destruir lista" << endl;
    cout << "6. Sair" << endl;
    cout << "Escolha uma opcao: ";
    getline(cin, entrada);

    if(entrada.size() == 1 and entrada[0] >= '1' and entrada[0] <= '6')
        return entrada[0] - '0';
    return 0;
}

string pedeNomeArquivo(string mensagem){
    string nome;
    cout << mensagem;
    getline(cin, nome);
    while(nome.empty()){
        cout << "O nome nao pode ser vazio. " << mensagem;
        getline(cin, nome);
    }
    return nome;
}

bool lerColunas(string nomeArq, Lista* &lista){
    string palavra;
    char ch;
    ifstream arq(nomeArq);

    if(!arq.is_open())
        return false;

    while(arq.get(ch)){
        if(ch == ' ' or ch == '\n' or ch == '\r' or ch == '\t'){
            if(palavra.size() >= 5 and palavra.size() <= 30)
                insereOrdenado(lista, palavra);
            palavra.clear();
        }
        else palavra += ch;
    }
    if(palavra.size() >= 5 and palavra.size() <= 30)
        insereOrdenado(lista, palavra);

    arq.close();
    return true;
}

void insereOrdenado(Lista* &lista, string palavra){
    Lista *ant = NULL;
    Lista *atual = lista;

    while(atual != NULL && strcmp(atual->palavra, palavra.c_str()) < 0){
        ant = atual;
        atual = atual->prox;
    }

    if(atual != NULL && strcmp(atual->palavra, palavra.c_str()) == 0){
        atual->cont++;
        return;
    }

    Lista *novo = new(nothrow) Lista;
    if(novo == NULL){
        cout << "Sem memoria"; cin.get();
        exit(0);
    }
    strcpy(novo->palavra, palavra.c_str());
    novo->cont = 1;
    novo->prox = atual;

    if(ant == NULL)
        lista = novo;
    else
        ant->prox = novo;
}

void exibelista(Lista* lista){
     if(lista == NULL){
        cout << "Lista vazia." << endl;
        return;
     }
     cout << endl << "PALAVRA                        FREQ" << endl;
     while(lista != NULL){
        cout << lista->palavra;
        for(int i = strlen(lista->palavra); i < 31; i++) cout << ' ';
        cout << lista->cont << endl;
        lista = lista->prox;
     }
     cout << endl;
}

bool salvarBinario(string nomeArq, Lista* lista){
    Registro reg;
    ofstream arq(nomeArq, ios::binary);

    if(!arq.is_open())
        return false;

    while(lista != NULL){
        memset(&reg, 0, sizeof(Registro));
        strcpy(reg.palavra, lista->palavra);
        reg.cont = lista->cont;
        arq.write((char*)&reg, sizeof(Registro));
        lista = lista->prox;
    }

    arq.close();
    return true;
}

void destroiLista(Lista* &lista){
    Lista *pAux;

    while(lista != NULL){
        pAux = lista;
        lista = lista->prox;
        delete pAux;
    }
}

bool exibeBinario(string nomeArq){
    Registro reg;
    int qtd = 0;
    ifstream arq(nomeArq, ios::binary);

    if(!arq.is_open())
        return false;

    cout << endl << "Conteudo do arquivo " << nomeArq << ":" << endl;
    cout << "PALAVRA                        FREQ" << endl;
    while(arq.read((char*)&reg, sizeof(Registro))){
        cout << reg.palavra;
        for(int i = strlen(reg.palavra); i < 31; i++) cout << ' ';
        cout << reg.cont << endl;
        qtd++;
    }
    if(qtd == 0)
        cout << "(arquivo vazio)" << endl;

    arq.close();
    return true;
}
