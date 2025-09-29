#ifndef NODOAVL_H
#define NODOAVL_H

#include <list>
using namespace std;

template <class T>
class NodoAVL
{
protected:
    T dato;
    NodoAVL<T>* hijoIzq;
    NodoAVL<T>* hijoDer;
    int altura;
public:
    NodoAVL();
    NodoAVL(T val);
    ~NodoAVL();
    T obtenerDato();
    void fijarDato(T val);
    NodoAVL<T>* obtenerHijoIzq();
    NodoAVL<T>* obtenerHijoDer();
    void fijarHijoIzq(NodoAVL<T>* izq);
    void fijarHijoDer(NodoAVL<T>* der);
    int obtenerAltura();
    void fijarAltura(int h);
    bool esHoja();
    void actualizarAltura();
    void inOrdenLista(list<T>& resultado);
};

#include "NodoAVL.hxx"
#endif