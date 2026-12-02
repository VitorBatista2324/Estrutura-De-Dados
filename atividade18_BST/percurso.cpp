#include <iostream>
#include <queue>
using namespace std;

struct No {
    int dado;
    No *esquerda;
    No *direita;
};

No* criarNo(int valor) {
    No* novo = new No;

    novo->dado = valor;
    novo->esquerda = nullptr;
    novo->direita = nullptr;

    return novo;
}

No* inserir(No* raiz, int valor) {
    if (raiz == nullptr) {
        return criarNo(valor);
    }

    if (valor < raiz->dado) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    else {
        raiz->direita = inserir(raiz->direita, valor);
    }

    return raiz;
}

void emOrdem(No* raiz) {
    if (raiz != nullptr) {
        emOrdem(raiz->esquerda);
        cout << raiz->dado << " ";
        emOrdem(raiz->direita);
    }
}

void posOrdem(No* raiz) {
    if (raiz != nullptr) {
        posOrdem(raiz->esquerda);
        posOrdem(raiz->direita);
        cout << raiz->dado << " ";
    }
}

void largura(No* raiz) {
    if (raiz == nullptr) {
        return;
    }

    queue<No*> fila;

    fila.push(raiz);

    while (!fila.empty()) {
        No* atual = fila.front();
        fila.pop();

        cout << atual->dado << " ";

        if (atual->esquerda != nullptr) {
            fila.push(atual->esquerda);
        }

        if (atual->direita != nullptr) {
            fila.push(atual->direita);
        }
    }
}

int main() {
    No* raiz = nullptr;

    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 70);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 40);
    raiz = inserir(raiz, 60);
    raiz = inserir(raiz, 80);

    cout << "Em ordem: ";
    emOrdem(raiz);

    cout << "\nPos-ordem: ";
    posOrdem(raiz);

    cout << "\nLargura: ";
    largura(raiz);

    return 0;
}