/***************************************************************************************************
* Programa: lista_con_clase.cpp
* Objetivo: Crear una lista enlazada mediante estructuras con punteros, eliminar un info y mostrar.
* Fecha: 19 de febrero del 2025
* Autor: Matías Olivares Morales
* Compilador: g++ (MinGW.org GCC-6.3.0-1) 6.3.0
* 
****************************************************************************************************/

#include <iostream>

using namespace std;

struct nodo {
    int info;
    nodo *sgte;
};

class Lista { 
    private:
        nodo *Head;
    public:
        Lista();
        ~Lista();
        void ingresar(int n);  // ingresa un elemento ordenado en la lista
        void eliminar(int n) ; // elimina un elemento en la lista y la reordena
        void mostrar_lista();
};

Lista::Lista() {
    Head = NULL;
}

Lista::~Lista() {

    nodo *q;

    while(Head != NULL){
        q = Head;
        Head = Head->sgte;
        delete q;
    }
}

void Lista::ingresar(int x) { // El 'Head' se modifica en ambito global (metodos de la clase)

    nodo *aux = new nodo; // Reservamos memoria para el nuevo nodo
    nodo *aux2; // No hace falta reservar, al ser auxiliar para reasignar nodos

    if (aux == NULL) {
        cout << "\nNo hay espacio en la memoria para crear la lista completa." << endl;
        exit(1);
    } 

    aux->info = x;
    aux->sgte = Head;

    if (Head == NULL || aux->info <= Head->info) {
        Head = aux;
    } else {
        aux2 = Head->sgte;
        while (aux2 != NULL && aux->info > aux2->info) {
            aux->sgte = aux2;
            aux2 = aux2->sgte;
        }
        aux->sgte->sgte = aux;
        aux->sgte = aux2;
    }
}

void Lista::eliminar(int x) {

    nodo *aux, *aux2;
    
    if (Head == NULL) {
        cout << "\nLa lista esta vacia." << endl;
    } else {
        aux = Head;
        if (Head->info == x) {
            Head = Head->sgte;
            delete aux;
        }
        else {
            do {
                aux2 = aux;
                aux = aux->sgte;
            } while (aux && (aux->info != x));
            
            if (aux != NULL) {
                aux2->sgte = aux->sgte;
                delete aux;
            } else {
                cout << "\nEl numero " << x << " no se encuentra en la lista." << endl;
            }
        }
    }
}

void Lista::mostrar_lista() {

    nodo *aux = Head; // Al solo mostrar, no es recomendable asignar nueva memoria

    if (aux == NULL) {
        cout << "\nLa lista esta vacia.\n" << endl;
    } else {
        cout << "\nHead -> ";
        while (aux != NULL) {
            cout << "[" << aux->info << "] -> ";
            aux = aux->sgte;
        }
        cout << "NULL" << endl;
    }
}

int main() {

    Lista L;
    int total, dato, x, i;

    cout << "\nCuantos numeros quiere ingresar a la lista? -> "; cin >> total;

    for (i = 0; i < total; i++) {
        cout << "\nIngrese un entero a la lista: "; cin >> dato;
        L.ingresar(dato);
    }

    L.mostrar_lista();
    cout << endl;

    cout << "\nIngrese un numero dentro de la lista para eliminar: "; cin >> x;

    L.eliminar(x);

    L.mostrar_lista();
    cout << endl;

    return 0;
}