
#include <stdio.h>

#define ASIENTO_RESERVADO_1 1
#define ASIENTO_RESERVADO_2 2
#define TOTAL_ASIENTOS 40
#define ASIENTOS_VENDIBLES 38

#define PRECIO_AMBATO 4.50
#define PRECIO_RIOBAMBA 6.00
#define PRECIO_CUENCA 12.00

#define DESC_COMPLETO 1.00
#define DESC_TERCERA_EDAD 0.50
#define DESC_ESTUDIANTE 0.70

#define COMISION_DEVOLUCION 0.10

struct Boleto {
    int numero_asiento;
    int tipo_pasajero;
    int destino;
    float precio_base;
    float descuento;
    float precio_final;
    int estado;
};

void inicializarAsientos(struct Boleto asientos[]);
void registrarBoleto(struct Boleto asientos[], int *boletos_vendidos, float *total_cobrado, int *pasajeros_ambato, int *pasajeros_riobamba, int *pasajeros_cuenca);
void mostrarBoleto(struct Boleto asientos[]);
void devolverBoleto(struct Boleto asientos[], int *boletos_vendidos, float *total_cobrado, float *total_devuelto, int *pasajeros_ambato, int *pasajeros_riobamba, int *pasajeros_cuenca);
void verDisponibilidad(struct Boleto asientos[]);
void cierreSalida(struct Boleto asientos[], int boletos_vendidos, float total_cobrado, float total_devuelto, int pasajeros_ambato, int pasajeros_riobamba, int pasajeros_cuenca);

int validarEnteroRango(const char *pregunta, int a, int b);
float validarFloatRango(const char *pregunta, float a, float b);
void leercadena(char *cadena, int n);
