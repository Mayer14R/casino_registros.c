#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_MAQ 6

typedef struct {
    int id;
    char nombre[32];
    int jugadas;
    float ganancias;
    float perdidas;
    float satisfaccion;
} Maquina;

Maquina casino[MAX_MAQ] = {
    {1, "Slot Deluxe",   250, 1200.5f,  950.0f, 4.3f},
    {2, "Lucky Seven",   180,  850.0f, 1020.5f, 3.8f},
    {3, "Mega Fortune",  300, 1750.0f,  990.0f, 4.6f},
    {4, "Panda Spin",    220,  980.0f,  870.0f, 4.1f},
    {5, "Neon Fruits",   140,  620.0f,  540.0f, 3.9f},
    {6, "Queen of Gold", 195, 1100.0f,  830.0f, 4.4f}
};

void menu();
void listar();
int  buscarIndexPorId(int id);
void registrarJugada(int id, int veces, float ingreso, float premio);
void actualizarSatisfaccion(int id, float nueva);
void reporteKPIs();
void mejoresYPeores();
void integrarDatosParaDecision();
void pressEnter();

void pressEnter() {
    printf("\nPresiona ENTER para continuar...");
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
    getchar();
}

int main(void) {
    srand((unsigned)time(NULL));
    printf("============================================\n");
    printf("   Sistema de Gestion - Casino (Registros)\n");
    printf("============================================\n");
    menu();
    printf("\nGracias por utilizar el sistema del Casino.\n");
    return 0;
}

void menu() {
    int op;
    do {
        printf("\nMenu principal\n");
        printf("1) Listar maquinas\n");
        printf("2) Registrar jugadas/ingresos/premios\n");
        printf("3) Actualizar satisfaccion (encuesta 1-5)\n");
        printf("4) Reporte de KPIs (totales y promedios)\n");
        printf("5) Mejores/Peores maquinas (neto y satisfaccion)\n");
        printf("6) Integrar datos cualitativos y cuantitativos\n");
        printf("7) Salir\n");
        printf("Opcion: ");
        if (scanf("%d", &op) != 1) { op = 7; }

        if (op == 1) {
            listar(); pressEnter();
        } else if (op == 2) {
            int id, veces; float ingreso, premio;
            printf("ID de maquina: "); scanf("%d", &id);
            printf("Veces/jugadas realizadas: "); scanf("%d", &veces);
            printf("Ingreso total de la sesion: "); scanf("%f", &ingreso);
            printf("Premios pagados en la sesion: "); scanf("%f", &premio);
            registrarJugada(id, veces, ingreso, premio);
            pressEnter();
        } else if (op == 3) {
            int id; float sat; 
            printf("ID de maquina: "); scanf("%d", &id);
            printf("Nueva satisfaccion (1.0 - 5.0): "); scanf("%f", &sat);
            actualizarSatisfaccion(id, sat);
            pressEnter();
        } else if (op == 4) {
            reporteKPIs(); pressEnter();
        } else if (op == 5) {
            mejoresYPeores(); pressEnter();
        } else if (op == 6) {
            integrarDatosParaDecision(); pressEnter();
        }
    } while (op != 7);
}

void listar() {
    printf("\n--- LISTA DE MAQUINAS ---\n");
    for (int i = 0; i < MAX_MAQ; i++) {
        float neto = casino[i].ganancias - casino[i].perdidas;
        printf("#%d %-14s | jugadas:%4d | ganancias:%7.2f | perdidas:%7.2f | neto:%7.2f | sat: %.1f\n",
            casino[i].id, casino[i].nombre, casino[i].jugadas, casino[i].ganancias,
            casino[i].perdidas, neto, casino[i].satisfaccion);
    }
}

int buscarIndexPorId(int id) {
    for (int i = 0; i < MAX_MAQ; i++) if (casino[i].id == id) return i;
    return -1;
}

void registrarJugada(int id, int veces, float ingreso, float premio) {
    int idx = buscarIndexPorId(id);
    if (idx < 0) {
        printf("ERROR: Maquina con id %d no encontrada.\n", id);
        return;
    }
    if (veces < 0 || ingreso < 0 || premio < 0) {
        printf("ERROR: Datos invalidos.\n");
        return;
    }
    casino[idx].jugadas   += veces;
    casino[idx].ganancias += ingreso;
    casino[idx].perdidas  += premio;
    printf("OK: Actualizada %s -> jugadas:%d, ganancias:%.2f, perdidas:%.2f\n",
        casino[idx].nombre, casino[idx].jugadas, casino[idx].ganancias, casino[idx].perdidas);
}

void actualizarSatisfaccion(int id, float nueva) {
    int idx = buscarIndexPorId(id);
    if (idx < 0) { printf("ERROR: Id no encontrado.\n"); return; }
    if (nueva < 1.0f) nueva = 1.0f;
    if (nueva > 5.0f) nueva = 5.0f;
    casino[idx].satisfaccion = nueva;
    printf("OK: Satisfaccion de %s ahora es %.1f\n", casino[idx].nombre, casino[idx].satisfaccion);
}

void reporteKPIs() {
    int totalJugadas = 0;
    float totalIngresos = 0.0f, totalPerdidas = 0.0f, totalNeto = 0.0f, promSat = 0.0f;
    for (int i = 0; i < MAX_MAQ; i++) {
        totalJugadas   += casino[i].jugadas;
        totalIngresos  += casino[i].ganancias;
        totalPerdidas  += casino[i].perdidas;
        totalNeto      += (casino[i].ganancias - casino[i].perdidas);
        promSat        += casino[i].satisfaccion;
    }
    promSat /= MAX_MAQ;
    printf("\n--- KPI DEL CASINO ---\n");
    printf("Total de jugadas: %d\n", totalJugadas);
    printf("Total ingresos   : $%.2f\n", totalIngresos);
    printf("Total perdidas   : $%.2f\n", totalPerdidas);
    printf("Ganancia neta    : $%.2f\n", totalNeto);
    printf("Satisfaccion prom: %.2f / 5.00\n", promSat);
}

void mejoresYPeores() {
    int imax = 0, imin = 0, isatMax = 0, isatMin = 0;
    for (int i = 1; i < MAX_MAQ; i++) {
        float netoI  = casino[i].ganancias - casino[i].perdidas;
        float netoMx = casino[imax].ganancias - casino[imax].perdidas;
        float netoMn = casino[imin].ganancias - casino[imin].perdidas;
        if (netoI > netoMx) imax = i;
        if (netoI < netoMn) imin = i;

        if (casino[i].satisfaccion > casino[isatMax].satisfaccion) isatMax = i;
        if (casino[i].satisfaccion < casino[isatMin].satisfaccion) isatMin = i;
    }
    printf("\n--- RENDIMIENTO ---\n");
    printf("Mejor NETO      : %s (%.2f)\n", casino[imax].nombre, casino[imax].ganancias - casino[imax].perdidas);
    printf("Peor  NETO      : %s (%.2f)\n", casino[imin].nombre, casino[imin].ganancias - casino[imin].perdidas);
    printf("Mayor SATISFACC : %s (%.1f)\n", casino[isatMax].nombre, casino[isatMax].satisfaccion);
    printf("Menor SATISFACC : %s (%.1f)\n", casino[isatMin].nombre, casino[isatMin].satisfaccion);
}

void integrarDatosParaDecision() {
    float sumaNeto = 0.0f; 
    for (int i = 0; i < MAX_MAQ; i++) sumaNeto += (casino[i].ganancias - casino[i].perdidas);
    float promNeto = sumaNeto / MAX_MAQ;

    printf("\n--- INTEGRACION CUALITATIVO + CUANTITATIVO ---\n");
    printf("Criterio: neto > promedio(%.2f) y satisfaccion >= 4.2\n", promNeto);
    for (int i = 0; i < MAX_MAQ; i++) {
        float neto = casino[i].ganancias - casino[i].perdidas;
        int invertir = (neto > promNeto && casino[i].satisfaccion >= 4.2f);
        printf("%-14s | neto:%7.2f | sat:%.1f | decision: %s\n",
               casino[i].nombre, neto, casino[i].satisfaccion, invertir ? "INVERTIR" : "REVISAR");
    }
}
