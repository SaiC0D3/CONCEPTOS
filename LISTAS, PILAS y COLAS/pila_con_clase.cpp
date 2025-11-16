/***************************************************************************************************
* Programa: pila_con_clase.cpp
* Objetivo: Crear una clase pila con los metodos pop, push y show siguiendo el metodo LIFO.
* Fecha: 30 de septiembre del 2025
* Autor: Matías Olivares Morales
* Compilador: g++ (MinGW.org GCC-6.3.0-1) 6.3.0
* 
****************************************************************************************************/

#include <iostream>
#include <stdlib.h>

using namespace std;

struct nodo{
    int info;
    nodo *sig;
};

class Pila { 
    private:
        nodo *Top;
    public:
        Pila();
        ~Pila();
        void push(int n); // ingresa un elemento en la cima de la pila
        void pop() ;      // elimina el primer elemento de la pila (en la cima)
        void mostrar_pila();
};

Pila::Pila() {

    Top = NULL;
}

Pila::~Pila() {

    nodo *q;

    while (Top != NULL) {
        q = Top;
        Top = Top->sig;
        delete q;
    }
}

void Pila::push(int n) {

    nodo *q;

    q = new nodo;

    if (q == NULL) {
		cout << "\nNo hay espacio de memoria suficiente" << endl;
		exit(1);
	}

    q->info = n;
    q->sig = Top;
    Top = q;
}

void Pila::pop() {

    nodo *q;

    if(Top != NULL) {
        q = Top;
        Top = Top->sig;
        delete q;
    }
}

void Pila::mostrar_pila() { // muestra la cima de la pila eliminando reiteradamente (en aux se guardan en orden inverso para luego rellenar la pila de nuevo)

    Pila P_aux;

    cout << "\nTop ->  ";
    while (Top != NULL) {
        cout << Top->info << "\n\t";
        P_aux.push(Top->info);
        pop();
    }
    
    while (P_aux.Top != NULL) {
        push(P_aux.Top->info);
        P_aux.pop();
    }
}

int main() {

    Pila P;
	int n;
    char op;

	do {
		cout << "\nIngrese un numero: ";
        cin >> n;

        P.push(n);
		
        cout << "\nDesea ingresar otro numero (S/N)?: ";
        cin >> op;

        if (op == 'N' || op == 'n') {
            break;
        }
	} while(op != 'N' || op != 'n');

	P.mostrar_pila();

	cout << "\nDesea eliminar la cima de la pila? (S/N): ";
    cin >> op;

    if (op == 'S' || op == 's') {
        P.pop();
    }

    P.mostrar_pila();

    cout << " \n";
    return 0;
}
