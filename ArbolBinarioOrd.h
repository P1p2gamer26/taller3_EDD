#ifndef ARBOLBINARIOORD_H
#define ARBOLBINARIOORD_H

#include "NodoBinario.h"
#include <list>
using namespace std;

template <class T>
class ArbolBinarioOrd
{
protected:
    NodoBinario<T>* raiz;
public:
    ArbolBinarioOrd();
    ~ArbolBinarioOrd();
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

#include "ArbolBinarioOrd.hxx"
#endif