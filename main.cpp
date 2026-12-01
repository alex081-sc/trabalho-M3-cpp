#include <iostream>
#include <fstream>

using namespace std;

typedef struct Nodo{
    char palavra[51];
    int cont;
    struct Nodo *prox;
} Lista;

void lerColunas(string);

int main()
{




    lerColunas("textoCols.txt");
    return 0;
}

void lerColunas(string nomeArq){
    string palavra;
    char ch;

    ifstream arq(nomeArq);
    while(arq.get(ch)){
        if(ch ==' ' or ch=='\n'){
            if(palavra.size()>=5)//arq << palavra;
            //strcpy(p.nome, nome.c_str())
            cout << palavra << endl;
            palavra.clear();
        }
        else palavra = palavra + ch;
    }
}
