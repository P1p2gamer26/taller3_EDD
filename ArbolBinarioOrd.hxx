#include "ArbolBinarioOrd.h"
#include <iostream>
#include <queue>

template <class T>
ArbolBinarioOrd<T>::ArbolBinarioOrd() {
    this->raiz = NULL;
}

template <class T>
ArbolBinarioOrd<T>::~ArbolBinarioOrd() {
    if (this->raiz != NULL) {
        delete this->raiz;
        this->raiz = NULL;
    }
}

template <class T>
bool ArbolBinarioOrd<T>::esVacio() {
    return this->raiz == NULL;
}

template <class T>
T ArbolBinarioOrd<T>::datoRaiz() {
    return this->raiz->obtenerDato();
}

template <class T>
int ArbolBinarioOrd<T>::altura() {
    if (this->esVacio())
        return -1;
    else
        return this->raiz->altura();
}

template <class T>
int ArbolBinarioOrd<T>::tamano() {
    if (this->esVacio()) return 0;
    
    queue<NodoBinario<T>*> cola;
    cola.push(this->raiz);
    int contador = 0;
    
    while (!cola.empty()) {
        NodoBinario<T>* nodo = cola.front();
        cola.pop();
        contador++;
        
        if (nodo->obtenerHijoIzq() != NULL)
            cola.push(nodo->obtenerHijoIzq());
        if (nodo->obtenerHijoDer() != NULL)
            cola.push(nodo->obtenerHijoDer());
    }
    return contador;
}

template <class T>
bool ArbolBinarioOrd<T>::insertar(T val) {
    if (this->esVacio()) {
        this->raiz = new NodoBinario<T>(val);
        return true;
    }
    
    NodoBinario<T>* nodo = this->raiz;
    NodoBinario<T>* padre = NULL;
    
    while (nodo != NULL) {
        padre = nodo;
        if (val < nodo->obtenerDato()) {
            nodo = nodo->obtenerHijoIzq();
        } else if (val > nodo->obtenerDato()) {
            nodo = nodo->obtenerHijoDer();
        } else {
            return false; // duplicado
        }
    }
    
    NodoBinario<T>* nuevo = new NodoBinario<T>(val);
    if (val < padre->obtenerDato()) {
        padre->fijarHijoIzq(nuevo);
    } else {
        padre->fijarHijoDer(nuevo);
    }
    return true;
}

template <class T>
bool ArbolBinarioOrd<T>::eliminar(T val) {
    NodoBinario<T>* nodo = this->raiz;
    NodoBinario<T>* padre = NULL;

    // Buscar nodo a eliminar
    while (nodo != NULL && nodo->obtenerDato() != val) {
        padre = nodo;
        if (val < nodo->obtenerDato()) {
            nodo = nodo->obtenerHijoIzq();
        } else {
            nodo = nodo->obtenerHijoDer();
        }
    }
    if (nodo == NULL) return false; // no encontrado

    // Caso 1: hoja
    if (nodo->esHoja()) {
        if (padre == NULL) {
            this->raiz = NULL;
        } else if (padre->obtenerHijoIzq() == nodo) {
            padre->fijarHijoIzq(NULL);
        } else {
            padre->fijarHijoDer(NULL);
        }
        delete nodo;
    }
    // Caso 2: un solo hijo
    else if (nodo->obtenerHijoIzq() == NULL || nodo->obtenerHijoDer() == NULL) {
        NodoBinario<T>* hijo = (nodo->obtenerHijoIzq() != NULL) ? nodo->obtenerHijoIzq() : nodo->obtenerHijoDer();
        if (padre == NULL) {
            this->raiz = hijo;
        } else if (padre->obtenerHijoIzq() == nodo) {
            padre->fijarHijoIzq(hijo);
        } else {
            padre->fijarHijoDer(hijo);
        }
        nodo->fijarHijoIzq(NULL);
        nodo->fijarHijoDer(NULL);
        delete nodo;
    }
    // Caso 3: dos hijos
    else {
        NodoBinario<T>* sucesor = nodo->obtenerHijoDer();
        NodoBinario<T>* padreSucesor = nodo;
        while (sucesor->obtenerHijoIzq() != NULL) {
            padreSucesor = sucesor;
            sucesor = sucesor->obtenerHijoIzq();
        }
        nodo->fijarDato(sucesor->obtenerDato());
        if (padreSucesor->obtenerHijoIzq() == sucesor) {
            padreSucesor->fijarHijoIzq(sucesor->obtenerHijoDer());
        } else {
            padreSucesor->fijarHijoDer(sucesor->obtenerHijoDer());
        }
        sucesor->fijarHijoIzq(NULL);
        sucesor->fijarHijoDer(NULL);
        delete sucesor;
    }
    return true;
}

template <class T>
bool ArbolBinarioOrd<T>::buscar(T val) {
    NodoBinario<T>* nodo = this->raiz;
    while (nodo != NULL) {
        if (val < nodo->obtenerDato()) {
            nodo = nodo->obtenerHijoIzq();
        } else if (val > nodo->obtenerDato()) {
            nodo = nodo->obtenerHijoDer();
        } else {
            return true;
        }
    }
    return false;
}

template <class T>
void ArbolBinarioOrd<T>::preOrden() {
    if (!this->esVacio())
        this->raiz->preOrden();
    cout << endl;
}

template <class T>
void ArbolBinarioOrd<T>::inOrden() {
    if (!this->esVacio())
        this->raiz->inOrden();
    cout << endl;
}

template <class T>
void ArbolBinarioOrd<T>::posOrden() {
    if (!this->esVacio())
        this->raiz->posOrden();
    cout << endl;
}

template <class T>
void ArbolBinarioOrd<T>::nivelOrden() {
    if (!this->esVacio()) {
        queue<NodoBinario<T>*> cola;
        cola.push(this->raiz);
        
        while (!cola.empty()) {
            NodoBinario<T>* nodo = cola.front();
            cola.pop();
            cout << nodo->obtenerDato() << " ";
            
            if (nodo->obtenerHijoIzq() != NULL)
                cola.push(nodo->obtenerHijoIzq());
            if (nodo->obtenerHijoDer() != NULL)
                cola.push(nodo->obtenerHijoDer());
        }
        cout << endl;
    }
}

template <class T>
list<T> ArbolBinarioOrd<T>::inordenLista() {
    list<T> resultado;
    if (!this->esVacio()) {
        this->raiz->inOrdenLista(resultado);
    }
    return resultado;
}