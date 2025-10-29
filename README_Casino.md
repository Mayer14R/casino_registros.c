# 🎰 El Casino — Registros y Arreglos de Registros en C

**Materia:** Programación 1 · **Unidad 6:** Tipos de datos estructurados (Registros)  
**Autor:** José Santiago Aranda Balderas · **Fecha:** Octubre 2025

## 📌 Descripción
Sistema en **C** para gestionar información de **máquinas tragamonedas** usando **registros (`struct`)** y **arreglos de registros**.  
Incluye operaciones de **alta/actualización**, **KPIs**, **ranking de rendimiento**, e **integración de datos cuantitativos (ingresos/jugadas)** con **cualitativos (satisfacción)** para apoyar decisiones.

## 🎯 Objetivos
- Demostrar el uso de `struct` y arreglos de `struct` en un caso real.
- Evidenciar **acceso a miembros** y **operaciones comunes** sobre registros.
- Integrar datos **cuantitativos + cualitativos** para decisiones informadas.
- Aplicar **sentencias de control** (`if-else`, `for`, `while`, `do-while`) en un menú interactivo.

## 🧪 Evidencia solicitada por el caso
- **Ventaja principal de `struct`:** agrupar datos heterogéneos bajo una entidad lógica (máquina).  
- **Inicialización de arreglo de registros:** ver bloque `casino[MAX_MAQ] = { ... }` en el código.  
- **Operaciones sobre registros:** actualización de jugadas/ingresos/premios; KPIs; ranking.  
- **Acceso a miembros de un arreglo:** `casino[i].campo` y búsqueda por `id`.  
- **Integración cualitativo+cuantitativo:** módulo `integrarDatosParaDecision()` con regla de negocio.

## ⚙️ Compilación y ejecución
```bash
gcc casino_registros.c -o casino
./casino
```

## 🧩 Estructura principal del código
- `typedef struct Maquina { ... } Maquina;` — definición del **registro**.
- `Maquina casino[MAX_MAQ] = { ... };` — **arreglo de registros** inicializado.
- `listar()` — imprime neto y satisfacción.
- `registrarJugada(id, veces, ingreso, premio)` — evidencia de **acceso y actualización**.
- `actualizarSatisfaccion(id, nueva)` — manejo de dato cualitativo.
- `reporteKPIs()` — totales y promedios.
- `mejoresYPeores()` — ranking por neto y por satisfacción.
- `integrarDatosParaDecision()` — mezcla métricas objetivas con percepción del cliente.

## 🖼️ Capturas sugeridas
- Menú principal.  
- Listado con neto y satisfacción.  
- Registro de jugadas/ingresos/premios.  
- KPI y ranking.  
- Integración de datos (INVERTIR / REVISAR).

## 📚 Referencias sugeridas (APA7)
- Deitel, P., & Deitel, H. (2021). *C: How to Program* (11th ed.). Pearson.  
- Kernighan, B. W., & Ritchie, D. M. (2018). *The C Programming Language* (2nd ed.). Prentice Hall.  
- Pérez, L. (2022). *Análisis de datos cualitativos y cuantitativos en entornos empresariales*. *Revista de Ingeniería y Tecnología Aplicada*, 10(4), 33–45.

---

> **Nota:** Renombra el archivo fuente a `casino_registros.c` si deseas seguir las instrucciones de compilación tal cual.
