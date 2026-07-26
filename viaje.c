#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "viaje.h"
#include "destino.h"

Viaje *raiz = NULL;

/* Buscar un viaje en el árbol */
Viaje *buscarViaje(Viaje *raiz, int codigoViaje)
{
    if(raiz == NULL)
    {
        return NULL;
    }

    if(codigoViaje == raiz->codigoViaje)
    {
        return raiz;
    }

    if(codigoViaje < raiz->codigoViaje)
    {
        return buscarViaje(raiz->izquierdo, codigoViaje);
    }

    return buscarViaje(raiz->derecho, codigoViaje);
}

/* --- ROTACIONES Y BALANCEO ROJI-NEGRO --- */

void rotarIzquierda(Viaje **raiz, Viaje *x)
{
    Viaje *y = x->derecho;
    x->derecho = y->izquierdo;

    if (y->izquierdo != NULL)
        y->izquierdo->padre = x;

    y->padre = x->padre;

    if (x->padre == NULL)
        *raiz = y;
    else if (x == x->padre->izquierdo)
        x->padre->izquierdo = y;
    else
        x->padre->derecho = y;

    y->izquierdo = x;
    x->padre = y;
}

void rotarDerecha(Viaje **raiz, Viaje *y)
{
    Viaje *x = y->izquierdo;
    y->izquierdo = x->derecho;

    if (x->derecho != NULL)
        x->derecho->padre = y;

    x->padre = y->padre;

    if (y->padre == NULL)
        *raiz = x;
    else if (y == y->padre->derecho)
        y->padre->derecho = x;
    else
        y->padre->izquierdo = x;

    x->derecho = y;
    y->padre = x;
}

void balancearInsertarViaje(Viaje **raiz, Viaje *z)
{
    while (z->padre != NULL && z->padre->color == ROJO)
    {
        if (z->padre == z->padre->padre->izquierdo)
        {
            Viaje *y = z->padre->padre->derecho; // Tío
            if (y != NULL && y->color == ROJO)
            {
                z->padre->color = NEGRO;
                y->color = NEGRO;
                z->padre->padre->color = ROJO;
                z = z->padre->padre;
            }
            else
            {
                if (z == z->padre->derecho)
                {
                    z = z->padre;
                    rotarIzquierda(raiz, z);
                }
                z->padre->color = NEGRO;
                z->padre->padre->color = ROJO;
                rotarDerecha(raiz, z->padre->padre);
            }
        }
        else
        {
            Viaje *y = z->padre->padre->izquierdo; // Tío
            if (y != NULL && y->color == ROJO)
            {
                z->padre->color = NEGRO;
                y->color = NEGRO;
                z->padre->padre->color = ROJO;
                z = z->padre->padre;
            }
            else
            {
                if (z == z->padre->izquierdo)
                {
                    z = z->padre;
                    rotarDerecha(raiz, z);
                }
                z->padre->color = NEGRO;
                z->padre->padre->color = ROJO;
                rotarIzquierda(raiz, z->padre->padre);
            }
        }
    }
    (*raiz)->color = NEGRO; // La raíz principal siempre debe ser NEGRA
}

/* Insertar e implementar balanceo Roji-Negro */
void insertarViajeBST(Viaje **raiz, Viaje *nuevo)
{
    Viaje *y = NULL;
    Viaje *x = *raiz;

    while (x != NULL)
    {
        y = x;
        if (nuevo->codigoViaje < x->codigoViaje)
            x = x->izquierdo;
        else
            x = x->derecho;
    }

    nuevo->padre = y;

    if (y == NULL)
        *raiz = nuevo;
    else if (nuevo->codigoViaje < y->codigoViaje)
        y->izquierdo = nuevo;
    else
        y->derecho = nuevo;

    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;
    nuevo->color = ROJO;

    balancearInsertarViaje(raiz, nuevo);
}

/* Registrar un viaje dentro de su Destino */
void registrarViaje()
{
    printf("\n*** ENTRE A registrarViaje ***\n");
    int codigoDestino;

    printf("\n========== REGISTRAR VIAJE ==========\n");

    // 1. Pedimos primero el destino para saber dónde va el árbol
    printf("Codigo del destino: ");
    scanf("%d", &codigoDestino);

    Destino *dest = buscarDestino(codigoDestino);
    if (dest == NULL)
    {
        printf("\nEl destino no existe.\n");
        return;
    }

    Viaje *nuevo = (Viaje *)malloc(sizeof(Viaje));
    if (nuevo == NULL)
    {
        printf("\nError al reservar memoria.\n");
        return;
    }

    printf("Codigo del viaje: ");
    scanf("%d", &nuevo->codigoViaje);

    // Validar duplicado dentro del árbol de ESE destino
    if (buscarViaje(dest->raizViajes, nuevo->codigoViaje) != NULL)
    {
        printf("\nYa existe un viaje con ese codigo en este destino.\n");
        free(nuevo);
        return;
    }

    nuevo->codigoDestino = codigoDestino;

    printf("Fecha (dd/mm/aaaa): ");
    scanf(" %14s", nuevo->fecha);

    printf("Hora (hh:mm): ");
    scanf(" %9s", nuevo->hora);

    printf("Capacidad: ");
    scanf("%d", &nuevo->capacidad);

    // Insertar directamente en la raíz de viajes de dicho destino
    insertarViajeBST(&(dest->raizViajes), nuevo);

    printf("\nViaje registrado correctamente en el destino %d.\n", codigoDestino);
}

/* Consultar un viaje de un destino específico */
void consultarViaje()
{
    int codigoDestino, codigoViaje;

    printf("\n========== CONSULTAR VIAJE ==========\n");

    printf("Ingrese el codigo del destino: ");
    scanf("%d", &codigoDestino);

    Destino *dest = buscarDestino(codigoDestino);
    if (dest == NULL)
    {
        printf("\nEl destino no existe.\n");
        return;
    }

    printf("Ingrese el codigo del viaje: ");
    scanf("%d", &codigoViaje);

    Viaje *viaje = buscarViaje(dest->raizViajes, codigoViaje);

    if (viaje == NULL)
    {
        printf("\nNo existe un viaje con ese codigo en este destino.\n");
        return;
    }

    printf("\n========== INFORMACION DEL VIAJE ==========\n");
    printf("Codigo del viaje : %d\n", viaje->codigoViaje);
    printf("Codigo destino   : %d\n", viaje->codigoDestino);
    printf("Fecha            : %s\n", viaje->fecha);
    printf("Hora             : %s\n", viaje->hora);
    printf("Capacidad        : %d\n", viaje->capacidad);
}

void mostrarArbol(Viaje *raiz)
{
    if (raiz == NULL)
    {
        return;
    }

    mostrarArbol(raiz->izquierdo);

    printf("\n==============================\n");
    printf("Codigo viaje   : %d\n", raiz->codigoViaje);
    printf("Codigo destino : %d\n", raiz->codigoDestino);
    printf("Fecha          : %s\n", raiz->fecha);
    printf("Hora           : %s\n", raiz->hora);
    printf("Capacidad      : %d\n", raiz->capacidad);

    mostrarArbol(raiz->derecho);
}

void realizarEmbarque()
{
    int codigoDestino, codigoViaje;

    printf("\n========== REALIZAR EMBARQUE ==========\n");

    printf("Codigo del destino: ");
    scanf("%d", &codigoDestino);

    Destino *destino = buscarDestino(codigoDestino);
    if (destino == NULL)
    {
        printf("\nEl destino no existe.\n");
        return;
    }

    printf("Codigo del viaje: ");
    scanf("%d", &codigoViaje);

    Viaje *viaje = buscarViaje(destino->raizViajes, codigoViaje);
    if (viaje == NULL)
    {
        printf("\nEl viaje no existe en este destino.\n");
        return;
    }

    if (destino->frente == NULL)
    {
        printf("\nNo hay pasajeros para embarcar.\n");
        return;
    }

    Pasajero *embarca = destino->frente;

    printf("\nPasajero embarcado correctamente.\n");
    printf("Documento : %d\n", embarca->documento);
    printf("Nombre    : %s\n", embarca->nombre);

    destino->frente = embarca->siguiente;

    if (destino->frente == NULL)
    {
        destino->final = NULL;
    }

    free(embarca);

    viaje->capacidad--;

    printf("Cupos disponibles: %d\n", viaje->capacidad);
}