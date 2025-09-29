#ifndef ARBOLAVL_H
#define ARBOLAVL_H

#include "NodoAVL.h"
#include <list>
using namespace std;

template <class T>
class ArbolAVL
{
protected:
    NodoAVL<T>* raiz;
    
    // Metodos auxiliares para balanceo
    int obtenerBalance(NodoAVL<T>* nodo);
    void actualizarAltura(NodoAVL<T>* nodo);
    NodoAVL<T>* rotacionDerecha(NodoAVL<T>* y);
    NodoAVL<T>* rotacionIzquierda(NodoAVL<T>* x);
    NodoAVL<T>* insertarRecursivo(NodoAVL<T>* nodo, T val);
    NodoAVL<T>* eliminarRecursivo(NodoAVL<T>* nodo, T val);
    NodoAVL<T>* encontrarMinimo(NodoAVL<T>* nodo);

    // Metodos auxiliares para recorridos
    void preOrdenRecursivo(NodoAVL<T>* nodo);
    void inOrdenRecursivo(NodoAVL<T>* nodo);
    void posOrdenRecursivo(NodoAVL<T>* nodo);
    
public:
    ArbolAVL();
    ~ArbolAVL();
    bool esVacio();
    T datoRaiz();
    int altura();
    int tamano();
    bool insertar(T val);
    bool eliminar(T val);
    bool buscar(T val);
    void preOrden();
    void inOrden();
    void posOrden();
    void nivelOrden();
    list<T> inordenLista();
};

#include "ArbolAVL.hxx"
#endif