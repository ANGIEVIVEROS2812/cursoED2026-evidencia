#ifndef VIAJE_H
#define VIAJE_H

#define ROJO 1
#define NEGRO 0

typedef struct Viaje
{
    int codigoViaje;
    int codigoDestino;
    char fecha[15];
    char hora[10];
    int capacidad;

    int color;

    struct Viaje *padre;
    struct Viaje *izquierdo;
    struct Viaje *derecho;

} Viaje;
extern Viaje *raiz;
void registrarViaje();
void consultarViaje();
void mostrarArbol(Viaje *raiz);
void realizarEmbarque();
void insertarViajeBST(Viaje **raiz, Viaje *nuevo);

Viaje *buscarViaje(Viaje *raiz, int codigoViaje);
Viaje *insertarViaje(Viaje *raiz, Viaje *nuevo);

#endif
