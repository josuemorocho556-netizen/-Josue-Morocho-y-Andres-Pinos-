#include <stdio.h>
#include <string.h>
#include "boletos.h"

float validarFloatRango(const char *pregunta, float a, float b) {
    float num;
    int val;
    do {
        printf("%s", pregunta);
        val = scanf("%f", &num);
        while(getchar() != '\n');
        if (val != 1 || num > b || num < a) {
            printf("Valor invalido. Intente de nuevo.\n");
        }
    } while (val != 1 || num < a || num > b);
    return num;
}

int validarEnteroRango(const char *pregunta, int a, int b) {
    int num;
    int val;
    do {
        printf("%s", pregunta);
        val = scanf("%d", &num);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ') val = 0;
        }
        if (val != 1 || num > b || num < a) {
            printf("Valor invalido. Intente de nuevo.\n");
        }
    } while (val != 1 || num < a || num > b);
    return num;
}

void leercadena(char *cadena, int n) {
    fgets(cadena, n, stdin);
    int len = strlen(cadena) - 1;
    if (len > 0 && cadena[len] == '\n') {
        cadena[len] = '\0';
    }
}

void inicializarAsientos(struct Boleto asientos[]) {
    for (int i = 0; i < TOTAL_ASIENTOS; i++) {
        asientos[i].numero_asiento = i + 1;
        asientos[i].tipo_pasajero = 0;
        asientos[i].destino = 0;
        asientos[i].precio_base = 0;
        asientos[i].descuento = 0;
        asientos[i].precio_final = 0;
        asientos[i].estado = 0;
    }
    printf("Sistema inicializado. Listos para vender boletos.\n\n");
}

void registrarBoleto(struct Boleto asientos[], int *boletos_vendidos, float *total_cobrado, int *pasajeros_ambato, int *pasajeros_riobamba, int *pasajeros_cuenca) {

    int numero_asiento, tipo_pasajero, destino;
    float precio_base, descuento, precio_final;
    float factor_descuento;
    printf("El asiento 1 y 2 estan reservados.\n");
    do {
        numero_asiento = validarEnteroRango("Ingrese numero de asiento (3-40): ", 3, TOTAL_ASIENTOS);

        if (numero_asiento == ASIENTO_RESERVADO_1 || numero_asiento == ASIENTO_RESERVADO_2) {
            printf("Asiento reservado. Intente otro.\n");
            continue;
        }

        if (asientos[numero_asiento - 1].estado == 1) {
            printf("Asiento ya vendido. Intente otro.\n");
            continue;
        }

        break;
    } while (1);

    tipo_pasajero = validarEnteroRango("Tipo de pasajero (1=Completo, 2=Tercera edad, 3=Estudiante): ", 1, 3);

    destino = validarEnteroRango("Destino (1=Ambato, 2=Riobamba, 3=Cuenca): ", 1, 3);

    if (destino == 1) {
        precio_base = PRECIO_AMBATO;
    } else if (destino == 2) {
        precio_base = PRECIO_RIOBAMBA;
    } else {
        precio_base = PRECIO_CUENCA;
    }

    if (tipo_pasajero == 1) {
        factor_descuento = DESC_COMPLETO;
    } else if (tipo_pasajero == 2) {
        factor_descuento = DESC_TERCERA_EDAD;
    } else {
        factor_descuento = DESC_ESTUDIANTE;
    }

    descuento = precio_base - (precio_base * factor_descuento);
    precio_final = precio_base * factor_descuento;

    printf("\n========== BOLETO REGISTRADO ==========\n");
    printf("Asiento: %d\n", numero_asiento);
    printf("Tipo: ");
    if (tipo_pasajero == 1) printf("Pasaje Completo\n");
    else if (tipo_pasajero == 2) printf("Tercera Edad (50 porciento)\n");
    else printf("Estudiante (70 porciento)\n");

    printf("Destino: ");
    if (destino == 1) printf("Ambato\n");
    else if (destino == 2) printf("Riobamba\n");
    else printf("Cuenca\n");

    printf("Precio base: $%.2f\n", precio_base);
    printf("Descuento: $%.2f\n", descuento);
    printf("PRECIO FINAL: $%.2f\n", precio_final);
    printf("=======================================\n\n");

    asientos[numero_asiento - 1].numero_asiento = numero_asiento;
    asientos[numero_asiento - 1].tipo_pasajero = tipo_pasajero;
    asientos[numero_asiento - 1].destino = destino;
    asientos[numero_asiento - 1].precio_base = precio_base;
    asientos[numero_asiento - 1].descuento = descuento;
    asientos[numero_asiento - 1].precio_final = precio_final;
    asientos[numero_asiento - 1].estado = 1;

    *boletos_vendidos += 1;
    *total_cobrado += precio_final;

    if (destino == 1) {
        *pasajeros_ambato += 1;
    } else if (destino == 2) {
        *pasajeros_riobamba += 1;
    } else {
        *pasajeros_cuenca += 1;
    }
}

void mostrarBoleto(struct Boleto asientos[]) {
    int numero_asiento = validarEnteroRango("Ingrese numero de asiento a consultar: ", 1, TOTAL_ASIENTOS);

    if (numero_asiento == ASIENTO_RESERVADO_1 || numero_asiento == ASIENTO_RESERVADO_2) {
        printf("Asiento reservado.\n\n");
        return;
    }

    struct Boleto boleto = asientos[numero_asiento - 1];

    if (boleto.estado == 0) {
        printf("Asiento %d: LIBRE\n\n", numero_asiento);
        return;
    }

    printf("\n========== DETALLES DEL BOLETO ==========\n");
    printf("Asiento: %d\n", boleto.numero_asiento);
    char *tipos[] = {"Pasaje Completo", "Tercera Edad (50 porciento)", "Estudiante (70 porciento)"};
    char *destinos[] = {"Ambato", "Riobamba", "Cuenca"};

    printf("Tipo: %s\n", tipos[boleto.tipo_pasajero - 1]);
    printf("Destino: %s\n", destinos[boleto.destino - 1]);
    printf("Precio base: $%.2f\n", boleto.precio_base);
    printf("Descuento: $%.2f\n", boleto.descuento);
    printf("PRECIO PAGADO: $%.2f\n", boleto.precio_final);
    printf("Estado: VENDIDO\n");
    printf("=======================================\n\n");
}

void devolverBoleto(struct Boleto asientos[], int *boletos_vendidos, float *total_cobrado, float *total_devuelto, int *pasajeros_ambato, int *pasajeros_riobamba, int *pasajeros_cuenca) {

    int numero_asiento = validarEnteroRango("Ingrese numero de asiento a devolver: ", 3, TOTAL_ASIENTOS);

    if (numero_asiento == ASIENTO_RESERVADO_1 || numero_asiento == ASIENTO_RESERVADO_2) {
        printf("No se puede devolver asiento reservado.\n\n");
        return;
    }

    struct Boleto boleto = asientos[numero_asiento - 1];

    if (boleto.estado == 0) {
        printf("Asiento %d no fue vendido.\n\n", numero_asiento);
        return;
    }

    float devolucion = boleto.precio_final * (1 - COMISION_DEVOLUCION);
    float comision = boleto.precio_final * COMISION_DEVOLUCION;

    printf("\n========== DEVOLUCIÓN PROCESADA ==========\n");
    printf("Asiento: %d\n", numero_asiento);
    printf("Monto original: $%.2f\n", boleto.precio_final);
    printf("Comision (10%%): $%.2f\n", comision);
    printf("DEVOLUCION AL CLIENTE: $%.2f\n", devolucion);
    printf("=========================================\n\n");

    *boletos_vendidos -= 1;
    *total_cobrado -= boleto.precio_final;
    *total_devuelto += devolucion;

    if (boleto.destino == 1) {
        *pasajeros_ambato -= 1;
    } else if (boleto.destino == 2) {
        *pasajeros_riobamba -= 1;
    } else {
        *pasajeros_cuenca -= 1;
    }

    asientos[numero_asiento - 1].numero_asiento = numero_asiento;
    asientos[numero_asiento - 1].tipo_pasajero = 0;
    asientos[numero_asiento - 1].destino = 0;
    asientos[numero_asiento - 1].precio_base = 0;
    asientos[numero_asiento - 1].descuento = 0;
    asientos[numero_asiento - 1].precio_final = 0;
    asientos[numero_asiento - 1].estado = 0;
}

void verDisponibilidad(struct Boleto asientos[]) {
    int libres = 0;

    printf("\n========== ESTADO DE ASIENTOS ==========\n");
    printf("Asientos reservados: 1, 2\n");
    printf("Rango vendible: 3-40\n\n");

    for (int i = 2; i < TOTAL_ASIENTOS; i++) {
        if (asientos[i].estado == 0) {
            printf("[%d-LIBRE] ", i + 1);
            libres++;
        } else {
            printf("[%d-VEND] ", i + 1);
        }
        if ((i - 1) % 5 == 0) printf("\n");
    }

    printf("\n\nAsientos disponibles: %d de %d\n", libres, ASIENTOS_VENDIBLES);
    printf("Porcentaje de ocupacion: %.2f%%\n", ((ASIENTOS_VENDIBLES - libres) * 100.0) / ASIENTOS_VENDIBLES);
    printf("=======================================\n\n");
}

void cierreSalida(struct Boleto asientos[], int boletos_vendidos, float total_cobrado, float total_devuelto, int pasajeros_ambato, int pasajeros_riobamba, int pasajeros_cuenca) {

    float neto_caja = total_cobrado - total_devuelto;
    float porcentaje_ocupacion = (boletos_vendidos * 100.0) / ASIENTOS_VENDIBLES;

    printf("\n\n");
    printf("------------------------------------------\n");
    printf("CIERRE DE SALIDA - 08:00 AM\n");
    printf("------------------------------------------\n\n");

    printf("RESUMEN FINANCIERO:\n");
    printf("  Total Cobrado:     $%.2f\n", total_cobrado);
    printf("  Total Devuelto:    $%.2f\n", total_devuelto);
    printf("  Neto en Caja:      $%.2f\n", neto_caja);

    printf("\nRESUMEN DE BOLETOS:\n");
    printf("  Boletos Vendidos:  %d de %d\n", boletos_vendidos, ASIENTOS_VENDIBLES);
    printf("  Porcentaje Ocupacion: %.2f%%\n", porcentaje_ocupacion);

    printf("\nPASAJEROS POR DESTINO:\n");
    printf("  A Ambato:          %d pasajeros\n", pasajeros_ambato);
    printf("  A Riobamba:        %d pasajeros\n", pasajeros_riobamba);
    printf("  A Cuenca:          %d pasajeros\n", pasajeros_cuenca);

    printf("\n------------------------------------------\n");
    printf("BUS LISTO PARA SALIDA\n");
    printf("------------------------------------------\n\n");
}