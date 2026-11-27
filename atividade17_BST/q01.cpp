#include <iostream>
#include <string>
using namespace std;

struct Aluno {
    int matricula;
    string nome;
    int idade;
};

struct NoArvore {
    Aluno data;
    NoArvore *esquerda;
    NoArvore *direita;
};


// QUESTAO 1 - INSERIR RECURSIVO

NoArvore* inserirBST(NoArvore *&raiz, Aluno aluno) {

    if(raiz == NULL) {
        NoArvore *novoNo = new NoArvore;

        novoNo->data = aluno;
        novoNo->esquerda = NULL;
        novoNo->direita = NULL;

        raiz = novoNo;
        return raiz;
    }

    if(aluno.matricula > raiz->data.matricula) {
        raiz->direita = inserirBST(raiz->direita, aluno);
    }

    if(aluno.matricula < raiz->data.matricula) {
        raiz->esquerda = inserirBST(raiz->esquerda, aluno);
    }

    return raiz;
}


// QUESTAO 1 - BUSCAR

NoArvore* buscaBST(NoArvore *&raiz, int matricula) {

    if(raiz == NULL || raiz->data.matricula == matricula) {
        return raiz;
    }

    if(matricula < raiz->data.matricula) {
        return buscaBST(raiz->esquerda, matricula);
    }
    else {
        return buscaBST(raiz->direita, matricula);
    }
}


// QUESTAO 1 - REMOVER

NoArvore* removerBST(NoArvore *&raiz, int matricula) {

    if(raiz == NULL) {
        return NULL;
    }

    if(matricula < raiz->data.matricula) {
        raiz->esquerda = removerBST(raiz->esquerda, matricula);
    }

    else if(matricula > raiz->data.matricula) {
        raiz->direita = removerBST(raiz->direita, matricula);
    }

    else {

        if(raiz->esquerda == NULL && raiz->direita == NULL) {

            delete raiz;
            raiz = NULL;
        }

        else if(raiz->esquerda == NULL) {

            NoArvore *aux = raiz;
            raiz = raiz->direita;
            delete aux;
        }

        else if(raiz->direita == NULL) {

            NoArvore *aux = raiz;
            raiz = raiz->esquerda;
            delete aux;
        }

        else {

            NoArvore *aux = raiz->esquerda;

            while(aux->direita != NULL) {
                aux = aux->direita;
            }

            raiz->data = aux->data;

            raiz->esquerda = removerBST(raiz->esquerda, aux->data.matricula);
        }
    }

    return raiz;
}


// QUESTAO 2 - INSERIR ITERATIVO

void inserirIterativo(NoArvore *&raiz, Aluno aluno) {

    NoArvore *novoNo = new NoArvore;

    novoNo->data = aluno;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;

    if(raiz == NULL) {
        raiz = novoNo;
        return;
    }

    NoArvore *aux = raiz;

    while(aux != NULL) {

        if(aluno.matricula < aux->data.matricula) {

            if(aux->esquerda == NULL) {
                aux->esquerda = novoNo;
                return;
            }

            aux = aux->esquerda;
        }

        else if(aluno.matricula > aux->data.matricula) {

            if(aux->direita == NULL) {
                aux->direita = novoNo;
                return;
            }

            aux = aux->direita;
        }

        else {
            delete novoNo;
            return;
        }
    }
}


// QUESTAO 3 - VERIFICAR SE E BST

bool verificarBST(NoArvore *raiz, long long menor, long long maior) {

    if(raiz == NULL) {
        return true;
    }

    if(raiz->data.matricula <= menor ||
       raiz->data.matricula >= maior) {
        return false;
    }

    return verificarBST(raiz->esquerda, menor, raiz->data.matricula) &&
           verificarBST(raiz->direita, raiz->data.matricula, maior);
}


// QUESTAO 4 - CONTAR ELEMENTOS

int contarElementos(NoArvore *raiz) {

    if(raiz == NULL) {
        return 0;
    }

    return 1 + contarElementos(raiz->esquerda)
             + contarElementos(raiz->direita);
}


// QUESTAO 4 - COMPARAR DUAS BST

bool compararElementos(NoArvore *arvore1, NoArvore *arvore2) {

    if(arvore1 == NULL) {
        return true;
    }

    if(buscaBST(arvore2, arvore1->data.matricula) == NULL) {
        return false;
    }

    return compararElementos(arvore1->esquerda, arvore2) &&
           compararElementos(arvore1->direita, arvore2);
}


bool mesmasBST(NoArvore *arvore1, NoArvore *arvore2) {

    if(contarElementos(arvore1) != contarElementos(arvore2)) {
        return false;
    }

    return compararElementos(arvore1, arvore2);
}


// MOSTRAR ALUNOS

void mostrarAlunos(NoArvore *raiz) {

    if(raiz != NULL) {

        mostrarAlunos(raiz->esquerda);

        cout << "Matricula: " << raiz->data.matricula << endl;
        cout << "Nome: " << raiz->data.nome << endl;
        cout << "Idade: " << raiz->data.idade << endl;
        cout << "-------------------" << endl;

        mostrarAlunos(raiz->direita);
    }
}


int main() {

    NoArvore *raiz = NULL;
    NoArvore *raiz2 = NULL;

    Aluno a1 = {100, "Joao", 20};
    Aluno a2 = {90, "Maria", 22};
    Aluno a3 = {110, "Pedro", 19};
    Aluno a4 = {120, "Ana", 21};
    Aluno a5 = {70, "Lucas", 23};
    Aluno a6 = {65, "Carlos", 20};

    // QUESTAO 1

    inserirBST(raiz, a1);
    inserirBST(raiz, a2);
    inserirBST(raiz, a3);
    inserirBST(raiz, a4);
    inserirBST(raiz, a5);
    inserirBST(raiz, a6);

    cout << "===== ALUNOS DA ARVORE =====" << endl;
    mostrarAlunos(raiz);


    // BUSCAR ALUNO

    cout << "\n===== BUSCAR ALUNO =====" << endl;

    NoArvore *resultado = buscaBST(raiz, 110);

    if(resultado != NULL) {
        cout << "Aluno encontrado: " << resultado->data.nome << endl;
    }
    else {
        cout << "Aluno nao encontrado" << endl;
    }


    // REMOVER ALUNO

    cout << "\n===== REMOVER ALUNO =====" << endl;

    removerBST(raiz, 110);

    mostrarAlunos(raiz);


    // QUESTAO 2

    cout << "\n===== INSERCAO ITERATIVA =====" << endl;

    Aluno a7 = {130, "Fernanda", 24};

    inserirIterativo(raiz, a7);

    mostrarAlunos(raiz);


    // QUESTAO 3

    cout << "\n===== VERIFICAR BST =====" << endl;

    if(verificarBST(raiz, -2147483649LL, 2147483648LL)) {
        cout << "A arvore e uma BST" << endl;
    }
    else {
        cout << "A arvore nao e uma BST" << endl;
    }


    // QUESTAO 4

    cout << "\n===== COMPARAR DUAS BST =====" << endl;

    inserirBST(raiz2, a1);
    inserirBST(raiz2, a2);
    inserirBST(raiz2, a4);
    inserirBST(raiz2, a5);
    inserirBST(raiz2, a6);
    inserirBST(raiz2, a7);

    if(mesmasBST(raiz, raiz2)) {
        cout << "As arvores possuem os mesmos elementos" << endl;
    }
    else {
        cout << "As arvores possuem elementos diferentes" << endl;
    }

    return 0;
}