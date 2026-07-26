#include <stdio.h>

#include "destino.h"
#include "pasajero.h"
#include "viaje.h"

void mostrarMenu()
{
    printf("\n");
    printf("===============================================\n");
    printf(" TERMINAL PORTUARIO TURISTICO DE BUENAVENTURA\n");
    printf("===============================================\n");
    printf("1. Registrar destino\n");
    printf("2. Registrar pasajero\n");
    printf("3. Mostrar pasajeros por destino\n");
    printf("4. Registrar viaje programado\n");
    printf("5. Buscar viaje\n");
    printf("6. Mostrar arbol de viajes\n");
    printf("7. Realizar embarque\n");
    printf("8. Consultar pasajero\n");
    printf("9. Mostrar destinos\n");
    printf("0. Salir\n");
    printf("===============================================\n");
    printf("Seleccione una opcion: ");
}

int main()
{
    int opcion;

    do
    {
        mostrarMenu();
        scanf("%d", &opcion);

        switch(opcion)
        {
            case 1:
                registrarDestino();
                break;

            case 2:
                registrarPasajero();
                break;

            case 3:
                printf("\nENTRO A LA OPCION 3\n");
                mostrarPasajerosDestino();
                break;

            case 4:
                registrarViaje();
                break;

            case 5:
                consultarViaje();
                break;

            case 6: {
                int codigoDestino;
                printf("\n========== MOSTRAR ARBOL DE VIAJES ==========\n");
                printf("Ingrese el codigo del destino: ");
                scanf("%d", &codigoDestino);

                Destino *dest = buscarDestino(codigoDestino);
                if (dest == NULL)
                {
                    printf("\nEl destino no existe.\n");
                }
                else if (dest->raizViajes == NULL)
                {
                    printf("\nNo hay viajes registrados para este destino.\n");
                }
                else
                {
                    mostrarArbol(dest->raizViajes);
                }
                break;
            }

            case 7:
                realizarEmbarque();
                break;

            case 8:
                consultarPasajero();
                break;

            case 9:
                mostrarDestinos();
                break;

            case 0:
                printf("\nGracias por usar el sistema.\n");
                break;

            default:
                printf("\nOpcion invalida.\n");
        }

    } while(opcion != 0);

    return 0;
}