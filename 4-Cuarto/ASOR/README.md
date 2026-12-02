# ASOR · Ampliación de Sistemas Operativos y Redes

**Curso:** 4º (complementaria) · **Lenguaje:** C

Programación de sistemas en Linux: sockets TCP/UDP, resolución de nombres, señales, tuberías y procesos. Material de preparación del examen práctico.

## Contenido

| Archivo | Qué hay |
|---|---|
| [`chuleta.md`](chuleta.md) / `chuleta.pdf` | Chuleta para el examen práctico |
| `sockets/` | Servidores y clientes TCP y UDP, y un servidor dual |
| `plantilla_tcp.c`, `tcp_server.c` | Plantillas de servidor TCP |
| `getaddrinfo.c` | Resolución de direcciones con `getaddrinfo` |
| `plantillasenal.c` | Manejo de señales |
| `plantillatuberia.c` | Comunicación entre procesos con tuberías |
| `señales/`, `tuberias/` | Ejercicios de señales y de comunicación entre procesos |
| `plantilla_udp.c` | Plantilla de servidor UDP |
| PDFs | Manual y guía del examen práctico, conversión de sockets y test de autoevaluación |

## Compilar

```bash
gcc -Wall programa.c -o programa
```
