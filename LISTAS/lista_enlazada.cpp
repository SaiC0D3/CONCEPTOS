/***************************************************************************************************
* Programa: lista_enlazada.cpp
* Objetivo: Crear una lista enlazada mediante estructuras con punteros, eliminar un dato y mostrar.
* Fecha: 19 de febrero del 2025
* Autor: Matías Olivares Morales
* Compilador: g++ (MinGW.org GCC-6.3.0-1) 6.3.0
* 
****************************************************************************************************/

#include <iostream>

using namespace std;

struct Lista {
    int dato;
    Lista *sgte;
};

// El * despues del tipo es igual que ponerlo antes del nombre (es semantico: para entender que la devolución es puntero)
Lista* ingresar_ordenado(int, Lista *); // Crea un nuevo nodo, reordena la cabeza y los nodos existentes y retorna la cabeza de la lista
Lista* eliminar_nodo(int x, Lista *head); // Elimina un nodo existente, reordena la cabeza y nodos existentes y retorna la cabeza de la lista
void mostrar_lista(Lista *); // Itera sobre los nodos referenciados desde la cabeza hasta NULL (recorre la lista enlazada)
void liberar_lista(Lista *); // Va eliminadno uno por uno los nodos, reordenando la cabeza, hasta dejar todo en NULL

int main() {

    Lista *head = NULL;

    int total, dato, x;

    cout << "\nCuantos numeros quiere ingresar a la lista? -> "; cin >> total;

    for (int i = 0; i < total; i++) {
        cout << "\nIngrese un entero a la lista: "; cin >> dato;
        head = ingresar_ordenado(dato, head);
    }

    mostrar_lista(head);
    cout << endl;

    cout << "\nIngrese un numero dentro de la lista para eliminar: "; cin >> x;

    head = eliminar_nodo(x, head);

    mostrar_lista(head);
    cout << endl;

    // Liberacion de memoria
    liberar_lista(head);

    return 0;
}

Lista* ingresar_ordenado(int x, Lista *head) { // Esta funcion retorna un puntero de tipo estructura 'Lista' (retorna la direccion de memoria de un dato con campos)

    Lista *nodo = new Lista; // Reservamos memoria para el nuevo nodo
    Lista *nodo2; // No hace falta reservar, al ser auxiliar para reasignar nodos

    if (nodo == NULL) {
        cout << "\nNo hay espacio en la memoria para crear la lista completa." << endl;
        return head;
    } 

    nodo->dato = x;
    nodo->sgte = head;

    if (head == NULL || nodo->dato <= head->dato) {
        head = nodo;
    } else {
        nodo2 = head->sgte;
        while (nodo2 != NULL && nodo->dato > nodo2->dato) {
            nodo->sgte = nodo2;
            nodo2 = nodo2->sgte;
        }
        nodo->sgte->sgte = nodo;
        nodo->sgte = nodo2;
    }

    return head;
}

Lista* eliminar_nodo(int x, Lista *head) {

    Lista *nodo3, *nodo2;
    
    if (head == NULL) {
        cout << "\nLa lista esta vacia." << endl;
    } else {
        nodo2 = head;
        if (head->dato == x) {
            head = head->sgte;
            delete nodo2;
        }
        else {
            do {
                nodo3 = nodo2;
                nodo2 = nodo2->sgte;
            } while (nodo2 && (nodo2->dato != x));
            
            if (nodo2 != NULL) {
                nodo3->sgte = nodo2->sgte;
                delete nodo2;
            } else {
                cout << "\nEl numero " << x << " no se encuentra en la lista." << endl;
            }
        }
    }
    return head;
}

void mostrar_lista(Lista *head) {

    Lista *nodo = head; // Al solo mostrar, no es recomendable asignar nueva memoria

    if (!nodo) {
        cout << "\nLa lista esta vacia.\n" << endl;
    } else {
        cout << endl;
        while (nodo != NULL) {
            cout << "[" << nodo->dato << "] -> ";
            nodo = nodo->sgte;
        }
        cout << "NULL" << endl;
    }
}

void liberar_lista(Lista *head) {
    while (head != NULL) {
        Lista *temp = head;
        head = head->sgte;
        delete temp;
    }
}