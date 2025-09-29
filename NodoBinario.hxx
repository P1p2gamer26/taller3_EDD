#include "NodoBinario.h"
#include <iostream>

template <class T>
NodoBinario<T>::NodoBinario() {
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
}

template <class T>
NodoBinario<T>::NodoBinario(T val) {
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
    this->dato = val;
}

template <class T>
NodoBinario<T>::~NodoBinario() {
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
T NodoBinario<T>::obtenerDato() {
    return this->dato;
}

template <class T>
void NodoBinario<T>::fijarDato(T val) {
    this->dato = val;
}

template <class T>
NodoBinario<T>* NodoBinario<T>::obtenerHijoIzq() {
    return this->hijoIzq;
}

template <class T>
NodoBinario<T>* NodoBinario<T>::obtenerHijoDer() {
    return this->hijoDer;
}

template <class T>
void NodoBinario<T>::fijarHijoIzq(NodoBinario<T>* izq) {
    this->hijoIzq = izq;
}

template <class T>
void NodoBinario<T>::fijarHijoDer(NodoBinario<T>* der) {
    this->hijoDer = der;
}

template <class T>
bool NodoBinario<T>::esHoja() {
    return (this->hijoIzq == NULL && this->hijoDer == NULL);
}

template <class T>
int NodoBinario<T>::altura() {
    if (this->esHoja()) {
        return 0;
    } else {
        int altIzq = -1, altDer = -1;
        if (this->hijoIzq != NULL)
            altIzq = this->hijoIzq->altura();
        if (this->hijoDer != NULL)
            altDer = this->hijoDer->altura();
        return (altIzq > altDer ? altIzq : altDer) + 1;
    }
}

template <class T>
void NodoBinario<T>::inOrden() {
    if (this->hijoIzq != NULL)
        this->hijoIzq->inOrden();
    cout << this->dato << " ";
    if (this->hijoDer != NULL)
        this->hijoDer->inOrden();
}

template <class T>
void NodoBinario<T>::inOrdenLista(list<T>& resultado) {
    if (this->hijoIzq != NULL)
        this->hijoIzq->inOrdenLista(resultado);
    resultado.push_back(this->dato);
    if (this->hijoDer != NULL)
        this->hijoDer->inOrdenLista(resultado);
}

template <class T>
void NodoBinario<T>::preOrden() {
    cout << this->dato << " ";
    if (this->hijoIzq != NULL)
        this->hijoIzq->preOrden();
    if (this->hijoDer != NULL)
        this->hijoDer->preOrden();
}

template <class T>
void NodoBinario<T>::posOrden() {
    if (this->hijoIzq != NULL)
        this->hijoIzq->posOrden();
    if (this->hijoDer != NULL)
        this->hijoDer->posOrden();
    cout << this->dato << " ";
}