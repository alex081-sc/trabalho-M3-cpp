#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

typedef struct Nodo{
    char palavra[51];
    int cont;
    struct Nodo *prox;
} Lista;

void lerColunas(string, Lista* &);
void insereOrdenado(Lista* &, string);
void exibelista(Lista*);


int main()
{
    Lista *umaLista = NULL;

    lerColunas("textoCols.txt", umaLista);

    exibelista(umaLista);
    return 0;
}

void lerColunas(string nomeArq, Lista* &lista){
    string palavra;
    char ch;
    Lista *pAux;
    ifstream arq(nomeArq);
    while(arq.get(ch)){
        if(ch ==' ' or ch=='\n'){
            if(palavra.size()>=5)//arq << palavra;
            //strcpy(p.palavra, palavra.c_str())
           //cout << palavra << endl;
            insereOrdenado(lista, palavra);
            palavra.clear();
        }
        else palavra = palavra + ch;
    }
}

void insereOrdenado(Lista* &lista, string palavra){
     Lista *p = lista;

     if(p==NULL){
        cout << "Sem memoria"; cin.get();
        exit(0);
     }
     strcpy(p->palavra, palavra.c_str());
     p->prox = lista;
     lista = p;
}

void exibelista(Lista* lista){

     while(lista != NULL){
        cout << lista->palavra << " " << lista->cont << endl;
        lista = lista->prox;
     }
     cout << endl;
}

