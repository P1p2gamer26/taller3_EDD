#include "ArbolBinarioOrd.h"
#include "ArbolAVL.h" 
#include <iostream>
#include <fstream>
#include <set>
#include <list>
#include <ctime>

using namespace std;

// FUNCIONES PARA ARBOL ROJINEGRO (std::set)

list<int> generarInorderSet(const set<int>& arbolRN) {
    list<int> resultado;
    for (int codigo : arbolRN) {
        resultado.push_back(codigo);
    }
    return resultado;
}

void guardarInordenEnArchivoSet(const list<int>& recorrido, const string& nombreArchivo) {
    ofstream salida(nombreArchivo);
    if (!salida.is_open()) {
        cerr << "Error creando archivo: " << nombreArchivo << endl;
        return;
    }
    for (int codigo : recorrido) {
        salida << codigo << "\n";
    }
    salida.close();
    cout << "Archivo generado: " << nombreArchivo << endl;
}

double procesarArchivoSet(const string& nombreArchivo, set<int>& arbolRN) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "Error abriendo archivo: " << nombreArchivo << endl;
        return 0.0;
    }

    string operacion;
    int codigo;

    clock_t inicio = clock();

    while (archivo >> operacion >> codigo) {
        if (operacion == "A") {
            arbolRN.insert(codigo);
        } else if (operacion == "E") {
            arbolRN.erase(codigo);
        }
    }

    clock_t fin = clock();
    archivo.close();

    return double(fin - inicio) / CLOCKS_PER_SEC;
}

// FUNCIONES PARA ARBOL BINARIO ORDENADO

list<int> generarInorderArbolBin(ArbolBinarioOrd<int>& arbolBin) {
    return arbolBin.inordenLista();
}

void guardarInordenEnArchivoArbolBin(const list<int>& recorrido, const string& nombreArchivo) {
    ofstream salida(nombreArchivo);
    if (!salida.is_open()) {
        cerr << "Error creando archivo: " << nombreArchivo << endl;
        return;
    }
    for (int codigo : recorrido) {
        salida << codigo << "\n";
    }
    salida.close();
    cout << "Archivo generado: " << nombreArchivo << endl;
}

double procesarArchivoArbolBin(const string& nombreArchivo, ArbolBinarioOrd<int>& arbolBin) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "Error abriendo archivo: " << nombreArchivo << endl;
        return 0.0;
    }

    string operacion;
    int codigo;

    clock_t inicio = clock();

    while (archivo >> operacion >> codigo) {
        if (operacion == "A") {
            arbolBin.insertar(codigo);
        } else if (operacion == "E") {
            arbolBin.eliminar(codigo);
        }
    }

    clock_t fin = clock();
    archivo.close();

    return double(fin - inicio) / CLOCKS_PER_SEC;
}

// FUNCIONES PARA ARBOL AVL

list<int> generarInorderAVL(ArbolAVL<int>& arbolAVL) {
    return arbolAVL.inordenLista();
}

void guardarInordenEnArchivoAVL(const list<int>& recorrido, const string& nombreArchivo) {
    ofstream salida(nombreArchivo);
    if (!salida.is_open()) {
        cerr << "Error creando archivo: " << nombreArchivo << endl;
        return;
    }
    for (int codigo : recorrido) {
        salida << codigo << "\n";
    }
    salida.close();
    cout << "Archivo generado: " << nombreArchivo << endl;
}

double procesarArchivoAVL(const string& nombreArchivo, ArbolAVL<int>& arbolAVL) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "Error abriendo archivo: " << nombreArchivo << endl;
        return 0.0;
    }

    string operacion;
    int codigo;

    clock_t inicio = clock();

    while (archivo >> operacion >> codigo) {
        if (operacion == "A") {
            arbolAVL.insertar(codigo);
        } else if (operacion == "E") {
            arbolAVL.eliminar(codigo);
        }
    }

    clock_t fin = clock();
    archivo.close();

    return double(fin - inicio) / CLOCKS_PER_SEC;
}

// MAIN 

int main() {
    string archivosEntrada[] = {"productCodes0.txt", "productCodes1.txt", "productCodes2.txt"};

    for (const string& nombreArchivo : archivosEntrada) {
        set<int> arbolRN;
        ArbolBinarioOrd<int> arbolBin;
        ArbolAVL<int> arbolAVL;
        
        // ARBOL ROJINEGRO (std::set)
        double tiempoSet = procesarArchivoSet(nombreArchivo, arbolRN);
        cout << "[ArbolRojoNegro] Tiempo de ejecucion: " << tiempoSet << " segundos" << endl;
        cout << "[ArbolRojoNegro] Elementos finales: " << arbolRN.size() << endl;
        
        list<int> recorridoRN = generarInorderSet(arbolRN);
        string archivoSalidaRN = "inorder_Set_" + nombreArchivo;
        guardarInordenEnArchivoSet(recorridoRN, archivoSalidaRN);
        
        cout << endl;
        
        // ARBOL BINARIO ORDENADO
        double tiempoBin = procesarArchivoArbolBin(nombreArchivo, arbolBin);
        cout << "[ArbolBinarioOrd] Tiempo de ejecucion: " << tiempoBin << " segundos" << endl;
        cout << "[ArbolBinarioOrd] Elementos finales: " << arbolBin.tamano() << endl;

        list<int> recorridoBin = generarInorderArbolBin(arbolBin);
        string archivoSalidaBin = "inorder_bin_" + nombreArchivo;
        guardarInordenEnArchivoArbolBin(recorridoBin, archivoSalidaBin);
        
        cout << endl;
        
        // ARBOL AVL
        double tiempoAVL = procesarArchivoAVL(nombreArchivo, arbolAVL);
        cout << "[ArbolAVL] Tiempo de ejecucion: " << tiempoAVL << " segundos" << endl;
        cout << "[ArbolAVL] Elementos finales: " << arbolAVL.tamano() << endl;

        list<int> recorridoAVL = generarInorderAVL(arbolAVL);
        string archivoSalidaAVL = "inorder_avl_" + nombreArchivo;
        guardarInordenEnArchivoAVL(recorridoAVL, archivoSalidaAVL);
        
        cout << "----------------------------------------" << endl << endl; //podemos quitarle 1 si quieren
    }

    cout << "Programa finalizado" << endl;
    return 0;
}