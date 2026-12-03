#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <new>

using namespace std;

typedef struct Nodo{
    char palavra[31];   // cada linha tem 30 colunas, entao uma palavra tem no maximo 30 letras
    int cont;
    struct Nodo *prox;
} Lista;

// registro gravado no arquivo binario: mesmos dados do nodo, sem o ponteiro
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

    // repete ate o usuario informar um arquivo que exista

    do{
        system("cls");
        cout << "--- Inicializacao do programa ---" << endl;
        opcao = mostrarInterface();
        cin.ignore();

        switch(opcao){
            case 1:
                system("cls");
                cout << "--- Ler arquivo ---" << endl;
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
                cout << endl << "Lista gerada a partir de " << nomeArq << ":";
                exibelista(umaLista);
                system("pause");
                break;

            case 3:
                // salva a lista no binario (o nome nao pode ser o mesmo do txt, senao apagaria o texto)
                system("cls");
                cout << "--- Salvar lista em arquivo binario ---" << endl;
                nomeBin = pedeNomeArquivo("Nome do arquivo binario a ser gerado (ex: lista.bin): ");
                while(nomeBin == nomeArq or !salvarBinario(nomeBin, umaLista)){
                    cout << "Nome invalido ou arquivo nao pode ser criado. Tente novamente." << endl;
                    nomeBin = pedeNomeArquivo("Nome do arquivo binario a ser gerado (ex: lista.bin): ");
                }
                cout << "Lista salva em " << nomeBin << "." << endl;
                system("pause");
                break;

            case 4:
                // le o binario de volta para conferir se a gravacao deu certo
                system("cls");
                cout << "--- Exibir arquivo binario ---" << endl;
                if(!exibeBinario(nomeBin))
                    cout << "Nao foi possivel abrir \"" << nomeBin << "\"." << endl;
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
                    system("pause");
                    cout << "Programa encerrado, até mais!" << endl;
                break;
            default:
                cout << "Opcao invalida!";
                system("pause");
                break;
            }
    }while(opcao != 6);
    return 0;

}

int mostrarInterface(){
    int opcao;
    cout << "1. Ler arquivo" << endl;
    cout << "2. Exibir lista" << endl;
    cout << "3. Salvar lista no arquivo binario" << endl;
    cout << "4. Exibir arquivo binario" << endl;
    cout << "5. Destruir lista" << endl;
    cout << "6. Sair" << endl;
    cout << "Escolha uma opcao: "; cin >> opcao;
    return opcao;
}

// le um nome de arquivo nao vazio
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

// percorre o arquivo caractere por caractere montando as palavras
// retorna false se o arquivo nao abrir
bool lerColunas(string nomeArq, Lista* &lista){
    string palavra;
    char ch;
    ifstream arq(nomeArq);

    if(!arq.is_open())
        return false;

    while(arq.get(ch)){
        // espaco, fim de linha (\n) e o \r do Windows separam as palavras
        if(ch == ' ' or ch == '\n' or ch == '\r' or ch == '\t'){
            // no maximo 30 letras, senao estoura o char[31]
            if(palavra.size() >= 5 and palavra.size() <= 30)
                insereOrdenado(lista, palavra);
            palavra.clear();
        }
        else palavra = palavra + ch;
    }
    // ultima palavra, caso o arquivo nao termine com quebra de linha
    if(palavra.size() >= 5 and palavra.size() <= 30)
        insereOrdenado(lista, palavra);

    arq.close();
    return true;
}

// insere mantendo a lista em ordem alfabetica
// se a palavra ja existe, so aumenta a frequencia
void insereOrdenado(Lista* &lista, string palavra){
    Lista *ant = NULL;
    Lista *atual = lista;

    // anda ate achar a posicao: para no primeiro nodo que nao e menor que a palavra
    while(atual != NULL && strcmp(atual->palavra, palavra.c_str()) < 0){
        ant = atual;
        atual = atual->prox;
    }

    // a palavra ja esta na lista
    if(atual != NULL && strcmp(atual->palavra, palavra.c_str()) == 0){
        atual->cont++;
        return;
    }

    // palavra nova: cria o nodo entre ant e atual
    Lista *novo = new(nothrow) Lista;
    if(novo == NULL){
        cout << "Sem memoria"; cin.get();
        exit(0);
    }
    strcpy(novo->palavra, palavra.c_str());
    novo->cont = 1;
    novo->prox = atual;

    if(ant == NULL)        // vai no inicio da lista
        lista = novo;
    else                   // vai no meio ou no fim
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

// grava cada nodo da lista como um Registro no arquivo binario
bool salvarBinario(string nomeArq, Lista* lista){
    Registro reg;
    ofstream arq(nomeArq, ios::binary);

    if(!arq.is_open())
        return false;

    while(lista != NULL){
        memset(&reg, 0, sizeof(Registro));   // limpa o lixo de memoria antes de gravar
        strcpy(reg.palavra, lista->palavra);
        reg.cont = lista->cont;
        arq.write((char*)&reg, sizeof(Registro));
        lista = lista->prox;
    }

    arq.close();
    return true;
}

// libera todos os nodos e deixa a lista vazia (NULL)
void destroiLista(Lista* &lista){
    Lista *pAux;

    while(lista != NULL){
        pAux = lista;
        lista = lista->prox;
        delete pAux;
    }
}

// le os registros do binario e mostra na tela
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
