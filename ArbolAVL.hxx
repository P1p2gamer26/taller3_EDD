#include "ArbolAVL.h"
#include <iostream>
#include <queue>
#include <algorithm>

template <class T>
ArbolAVL<T>::ArbolAVL() {
    this->raiz = NULL;
}

template <class T>
ArbolAVL<T>::~ArbolAVL() {
    if (this->raiz != NULL) {
        delete this->raiz;
        this->raiz = NULL;
    }
}

template <class T>
bool ArbolAVL<T>::esVacio() {
    return this->raiz == NULL;
}

template <class T>
T ArbolAVL<T>::datoRaiz() {
    return this->raiz->obtenerDato();
}

template <class T>
int ArbolAVL<T>::altura() {
    if (this->esVacio())
        return -1;
    else
        return this->raiz->obtenerAltura();
}

template <class T>
int ArbolAVL<T>::tamano() {
    if (this->esVacio()) return 0;
    
    queue<NodoAVL<T>*> cola;
    cola.push(this->raiz);
    int contador = 0;
    
    while (!cola.empty()) {
        NodoAVL<T>* nodo = cola.front();
        cola.pop();
        contador++;
        
        if (nodo->obtenerHijoIzq() != NULL)
            cola.push(nodo->obtenerHijoIzq());
        if (nodo->obtenerHijoDer() != NULL)
            cola.push(nodo->obtenerHijoDer());
    }
    return contador;
}

// METODOS DE BALANCEO

template <class T>
int ArbolAVL<T>::obtenerBalance(NodoAVL<T>* nodo) {
    if (nodo == NULL) return 0;
    int altIzq = (nodo->obtenerHijoIzq() != NULL) ? nodo->obtenerHijoIzq()->obtenerAltura() : -1;
    int altDer = (nodo->obtenerHijoDer() != NULL) ? nodo->obtenerHijoDer()->obtenerAltura() : -1;
    return altIzq - altDer;
}

template <class T>
void ArbolAVL<T>::actualizarAltura(NodoAVL<T>* nodo) {
    if (nodo != NULL) {
        nodo->actualizarAltura();
    }
}

template <class T>
NodoAVL<T>* ArbolAVL<T>::rotacionDerecha(NodoAVL<T>* y) {
    NodoAVL<T>* x = y->obtenerHijoIzq();
    NodoAVL<T>* T2 = x->obtenerHijoDer();
    
    // Realizar rotacion
    x->fijarHijoDer(y);
    y->fijarHijoIzq(T2);
    
    // Actualizar alturas
    actualizarAltura(y);
    actualizarAltura(x);
    
    return x;
}

template <class T>
NodoAVL<T>* ArbolAVL<T>::rotacionIzquierda(NodoAVL<T>* x) {
    NodoAVL<T>* y = x->obtenerHijoDer();
    NodoAVL<T>* T2 = y->obtenerHijoIzq();
    
    // Realizar rotacion
    y->fijarHijoIzq(x);
    x->fijarHijoDer(T2);
    
    // Actualizar alturas
    actualizarAltura(x);
    actualizarAltura(y);
    
    return y;
}

template <class T>
NodoAVL<T>* ArbolAVL<T>::encontrarMinimo(NodoAVL<T>* nodo) {
    NodoAVL<T>* actual = nodo;
    while (actual->obtenerHijoIzq() != NULL)
        actual = actual->obtenerHijoIzq();
    return actual;
}

// INSERCION RECURSIVA CON BALANCEO

template <class T>
NodoAVL<T>* ArbolAVL<T>::insertarRecursivo(NodoAVL<T>* nodo, T val) {
    // 1. Insercion normal en arbol binario
    if (nodo == NULL) {
        return new NodoAVL<T>(val);
    }
    
    if (val < nodo->obtenerDato()) {
        nodo->fijarHijoIzq(insertarRecursivo(nodo->obtenerHijoIzq(), val));
    } else if (val > nodo->obtenerDato()) {
        nodo->fijarHijoDer(insertarRecursivo(nodo->obtenerHijoDer(), val));
    } else {
        return nodo; // Duplicados no permitidos
    }
    
    // 2. Actualizar altura del nodo actual
    actualizarAltura(nodo);
    
    // 3. Obtener factor de balance
    int balance = obtenerBalance(nodo);
    
    // 4. Casos de desbalance
    
    // Izquierda-Izquierda
    if (balance > 1 && val < nodo->obtenerHijoIzq()->obtenerDato()) {
        return rotacionDerecha(nodo);
    }
    
    // Derecha-Derecha
    if (balance < -1 && val > nodo->obtenerHijoDer()->obtenerDato()) {
        return rotacionIzquierda(nodo);
    }
    
    // Izquierda-Derecha
    if (balance > 1 && val > nodo->obtenerHijoIzq()->obtenerDato()) {
        nodo->fijarHijoIzq(rotacionIzquierda(nodo->obtenerHijoIzq()));
        return rotacionDerecha(nodo);
    }
    
    // Derecha-Izquierda
    if (balance < -1 && val < nodo->obtenerHijoDer()->obtenerDato()) {
        nodo->fijarHijoDer(rotacionDerecha(nodo->obtenerHijoDer()));
        return rotacionIzquierda(nodo);
    }
    
    return nodo;
}

template <class T>
bool ArbolAVL<T>::insertar(T val) {
    if (this->esVacio()) {
        this->raiz = new NodoAVL<T>(val);
        return true;
    }
    
    this->raiz = insertarRecursivo(this->raiz, val);
    return true;
}

// ELIMINACION RECURSIVA CON BALANCEO

template <class T>
NodoAVL<T>* ArbolAVL<T>::eliminarRecursivo(NodoAVL<T>* nodo, T val) {
    if (nodo == NULL) return nodo;
    
    if (val < nodo->obtenerDato()) {
        nodo->fijarHijoIzq(eliminarRecursivo(nodo->obtenerHijoIzq(), val));
    } else if (val > nodo->obtenerDato()) {
        nodo->fijarHijoDer(eliminarRecursivo(nodo->obtenerHijoDer(), val));
    } else {
        // Nodo encontrado
        if (nodo->obtenerHijoIzq() == NULL || nodo->obtenerHijoDer() == NULL) {
            NodoAVL<T>* temp = nodo->obtenerHijoIzq() ? nodo->obtenerHijoIzq() : nodo->obtenerHijoDer();
            
            if (temp == NULL) {
                temp = nodo;
                nodo = NULL;
            } else {
                *nodo = *temp;
            }
            delete temp;
        } else {
            NodoAVL<T>* temp = encontrarMinimo(nodo->obtenerHijoDer());
            nodo->fijarDato(temp->obtenerDato());
            nodo->fijarHijoDer(eliminarRecursivo(nodo->obtenerHijoDer(), temp->obtenerDato()));
        }
    }
    
    if (nodo == NULL) return nodo;
    
    // Actualizar altura y balancear
    actualizarAltura(nodo);
    int balance = obtenerBalance(nodo);
    
    // Casos de balanceo (igual que en insercion)
    if (balance > 1 && obtenerBalance(nodo->obtenerHijoIzq()) >= 0) {
        return rotacionDerecha(nodo);
    }
    if (balance > 1 && obtenerBalance(nodo->obtenerHijoIzq()) < 0) {
        nodo->fijarHijoIzq(rotacionIzquierda(nodo->obtenerHijoIzq()));
        return rotacionDerecha(nodo);
    }
    if (balance < -1 && obtenerBalance(nodo->obtenerHijoDer()) <= 0) {
        return rotacionIzquierda(nodo);
    }
    if (balance < -1 && obtenerBalance(nodo->obtenerHijoDer()) > 0) {
        nodo->fijarHijoDer(rotacionDerecha(nodo->obtenerHijoDer()));
        return rotacionIzquierda(nodo);
    }
    
    return nodo;
}

template <class T>
bool ArbolAVL<T>::eliminar(T val) {
    if (this->esVacio()) return false;
    
    this->raiz = eliminarRecursivo(this->raiz, val);
    return true;
}

// METODOS RESTANTES

template <class T>
bool ArbolAVL<T>::buscar(T val) {
    NodoAVL<T>* nodo = this->raiz;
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
void ArbolAVL<T>::preOrdenRecursivo(NodoAVL<T>* nodo) {
    if (nodo != NULL) {
        cout << nodo->obtenerDato() << " ";
        preOrdenRecursivo(nodo->obtenerHijoIzq());
        preOrdenRecursivo(nodo->obtenerHijoDer());
    }
}

template <class T>
void ArbolAVL<T>::preOrden() {
    if (!this->esVacio()) {
        preOrdenRecursivo(this->raiz);
        cout << endl;
    }
}

template <class T>
void ArbolAVL<T>::inOrdenRecursivo(NodoAVL<T>* nodo) {
    if (nodo != NULL) {
        inOrdenRecursivo(nodo->obtenerHijoIzq());
        cout << nodo->obtenerDato() << " ";
        inOrdenRecursivo(nodo->obtenerHijoDer());
    }
}

template <class T>
void ArbolAVL<T>::inOrden() {
    if (!this->esVacio()) {
        inOrdenRecursivo(this->raiz);
        cout << endl;
    }
}

template <class T>
void ArbolAVL<T>::posOrdenRecursivo(NodoAVL<T>* nodo) {
    if (nodo != NULL) {
        posOrdenRecursivo(nodo->obtenerHijoIzq());
        posOrdenRecursivo(nodo->obtenerHijoDer());
        cout << nodo->obtenerDato() << " ";
    }
}

template <class T>
void ArbolAVL<T>::posOrden() {
    if (!this->esVacio()) {
        posOrdenRecursivo(this->raiz);
        cout << endl;
    }
}

template <class T>
void ArbolAVL<T>::nivelOrden() {
    if (!this->esVacio()) {
        queue<NodoAVL<T>*> cola;
        cola.push(this->raiz);
        
        while (!cola.empty()) {
            NodoAVL<T>* nodo = cola.front();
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
list<T> ArbolAVL<T>::inordenLista() {
    list<T> resultado;
    if (!this->esVacio()) {
        this->raiz->inOrdenLista(resultado);
    }
    return resultado;
}