/*****************************************************************************************************
* Programa: cola_con_clase.cpp
* Objetivo: Crear una clase cola con los metodos ingresar, eliminar y mostrar siguiendo el metodo FIFO.
* Fecha: 13 de noviembre del 2025
* Autor: Matías Olivares Morales
* Compilador: g++ (MinGW.org GCC-6.3.0-1) 6.3.0
* 
******************************************************************************************************/

#include <iostream>
#include <stdlib.h>

using namespace std;

struct nodo{
    int info;
    nodo *sig;
};

class Cola { 
    private:
        nodo *Ini, *Fin;
    public:
        Cola();
        ~Cola();
        void ingresar(int n); // ingresa un elemento en la cola
        void eliminar() ;     // elimina el ultimo elemento de la cola
        void mostrar_cola();
};

Cola::Cola() {

    Ini = Fin = NULL;
}

Cola::~Cola() {

    nodo *q;

    while (Ini != NULL) {
        q = Ini;
        Ini = Ini->sig;
        delete q;
    }
}

void Cola::ingresar(int n) {

    nodo *q;

    q = new nodo;

    if (q == NULL) {
		cout << "\nNo hay espacio de memoria suficiente" << endl;
		exit(1);
	}

    q->info = n;
    q->sig = NULL;

    if (Ini == NULL) {
        Ini = q;
        Fin = q;
    } else {
        Fin->sig = q;
        Fin = q;
    }
}

void Cola::eliminar() {

    nodo *q;

    if(Ini != NULL) {
        q = Ini;
        Ini = Ini->sig;
        delete q;
    } else {
        Fin = NULL;
    }
}

void Cola::mostrar_cola() {

    nodo *aux = Ini;

    cout << "\nIni ->  ";
    while (aux != NULL) {
        cout << aux->info << "  ";
        aux = aux->sig;
    }
    cout << "<- Fin " << endl;
}

int main() {

    Cola C;
	int n;
    char op;

	do {
		cout << "\nIngrese un numero: ";
        cin >> n;

        C.ingresar(n);
		
        cout << "\nDesea ingresar otro numero (S/N)?: ";
        cin >> op;

        if (op == 'N' || op == 'n') {
            break;
        }
	} while(op != 'N' || op != 'n');

	C.mostrar_cola();

	cout << "\nDesea eliminar el elmento inical de la cola? (S/N): ";
    cin >> op;

    if (op == 'S' || op == 's') {
        C.eliminar();
    }

    C.mostrar_cola();

    cout << " \n";
    return 0;
}
