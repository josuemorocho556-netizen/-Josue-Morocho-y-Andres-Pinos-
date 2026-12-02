#include <stdio.h>
#include <stdlib.h>
#include "boletos.h"

int main() {
    struct Boleto asientos[TOTAL_ASIENTOS];

    int boletos_vendidos = 0;
    float total_cobrado = 0.0;
    float total_devuelto = 0.0;
    int pasajeros_ambato = 0;
    int pasajeros_riobamba = 0;
    int pasajeros_cuenca = 0;

    int opcion;

    printf("----------------------------------------\n");
    printf("SISTEMA DE BOLETOS RUTA DEL SOL\n");
    printf("Ruta: Quito - Ambato - Riobamba - Cuenca\n");
    printf("----------------------------------------\n\n");

    inicializarAsientos(asientos);

    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Registrar boleto\n");
        printf("2. Consultar boleto\n");
        printf("3. Ver disponibilidad de asientos\n");
        printf("4. Devolver boleto\n");
        printf("5. Cierre de salida\n");
        printf("6. Salir del sistema\n");
        printf("====================================\n");

        opcion = validarEnteroRango("Seleccione una opcion: ", 1, 6);

        switch(opcion) {
            case 1:
                registrarBoleto(asientos, &boletos_vendidos, &total_cobrado, &pasajeros_ambato, &pasajeros_riobamba, &pasajeros_cuenca);
                break;
            case 2:
                mostrarBoleto(asientos);
                break;
            case 3:
                verDisponibilidad(asientos);
                break;
            case 4:
                devolverBoleto(asientos, &boletos_vendidos, &total_cobrado, &total_devuelto, &pasajeros_ambato, &pasajeros_riobamba, &pasajeros_cuenca);
                break;
            case 5:
                cierreSalida(asientos, boletos_vendidos, total_cobrado, total_devuelto, pasajeros_ambato, pasajeros_riobamba, pasajeros_cuenca);
                opcion = 6;
                break;
            case 6:
                printf("Saliendo del sistema...\n");
                break;
        }
    } while(opcion != 6);

    return 0;
}
