#include "NodoAVL.h"
#include <iostream>
#include <algorithm> // para max

template <class T>
NodoAVL<T>::NodoAVL() {
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
    this->altura = 0;
}

template <class T>
NodoAVL<T>::NodoAVL(T val) {
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
    this->dato = val;
    this->altura = 0;
}

template <class T>
NodoAVL<T>::~NodoAVL() {
    if (this->hijoIzq != NULL) {
        delete this->hijoIzq;
        this->hijoIzq = NULL;
    }
    if (this->hijoDer != NULL) {
        delete this->hijoDer;
        this->hijoDer = NULL;
    }
}

template <class T>
T NodoAVL<T>::obtenerDato() {
    return this->dato;
}

template <class T>
void NodoAVL<T>::fijarDato(T val) {
    this->dato = val;
}

template <class T>
NodoAVL<T>* NodoAVL<T>::obtenerHijoIzq() {
    return this->hijoIzq;
}

template <class T>
NodoAVL<T>* NodoAVL<T>::obtenerHijoDer() {
    return this->hijoDer;
}

template <class T>
void NodoAVL<T>::fijarHijoIzq(NodoAVL<T>* izq) {
    this->hijoIzq = izq;
}

template <class T>
void NodoAVL<T>::fijarHijoDer(NodoAVL<T>* der) {
    this->hijoDer = der;
}

template <class T>
int NodoAVL<T>::obtenerAltura() {
    return this->altura;
}

template <class T>
void NodoAVL<T>::fijarAltura(int h) {
    this->altura = h;
}

template <class T>
bool NodoAVL<T>::esHoja() {
    return (this->hijoIzq == NULL && this->hijoDer == NULL);
}

template <class T>
void NodoAVL<T>::actualizarAltura() {
    int altIzq = -1, altDer = -1;
    if (this->hijoIzq != NULL)
        altIzq = this->hijoIzq->obtenerAltura();
    if (this->hijoDer != NULL)
        altDer = this->hijoDer->obtenerAltura();
    this->altura = max(altIzq, altDer) + 1;
}

template <class T>
void NodoAVL<T>::inOrdenLista(list<T>& resultado) {
    if (this->hijoIzq != NULL)
        this->hijoIzq->inOrdenLista(resultado);
    resultado.push_back(this->dato);
    if (this->hijoDer != NULL)
        this->hijoDer->inOrdenLista(resultado);
}