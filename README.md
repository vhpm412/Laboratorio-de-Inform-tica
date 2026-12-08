# Laboratorio de Informática

**Asignatura:** Lógica de programación  
**Nombre:** Víctor Hamlet Peguero Márquez  
**Matrícula:** 2025-2843  
**Maestro:** Gamalier Reyes Del Carmen


## Descripción del caso
El laboratorio de informática del Centro Educativo Los Sabios controla sus computadoras en un cuaderno y a veces asigna equipos ocupados o dañados. Este programa de consola usa la clase `Computadora` para registrar los equipos y controlar su uso.

## Datos de entrada
- Por teclado: código, marca y memoria RAM (GB) de al menos 3 equipos.
- Opciones de los menús (número).
- Código del equipo sobre el que se quiere operar.

## Proceso
1. Se registran los equipos y se guardan en un `vector<Computadora>` con `push_back()`. Cada equipo inicia disponible y sin daños. La RAM debe ser mayor que cero.
2. El menú principal permite elegir un equipo, mostrar todos o salir.
3. Al elegir un equipo se puede: `asignar()`, `liberar()`, `reportarDano()`, `reparar()` y `mostrarInformacion()`.
4. Reglas:
   - Solo se asigna un equipo disponible y sin daños.
   - Solo se libera un equipo ocupado.
   - Solo se repara un equipo dañado.
   - Un equipo dañado deja de estar disponible hasta ser reparado.
5. Cuando una operación no se puede realizar, se muestra un mensaje claro.

## Salida
Mensajes de confirmación o error y el estado de cada equipo (Disponible, Ocupado o DANADO) con su código, marca y RAM.

## Capturas
Las siguientes capturas muestran el registro de los equipos y la lista de equipos registrados.

Registro inicial de tres equipos:

![Registro](captura1_registro.png)

Lista de los tres equipos registrados y su estado:

![Registro](captura2_lista.png)

## Compilar y ejecutar
```
g++ -std=c++11 -o lab main.cpp
./lab
```



