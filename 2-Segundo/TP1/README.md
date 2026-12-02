# TP1 · Tecnología de la Programación I

**Curso:** 2º · **Año académico:** 2021-22 · **Lenguaje:** Java

Práctica de la asignatura: **SuperCars**, un juego de coches por consola desarrollado de forma incremental para aplicar programación orientada a objetos (herencia, polimorfismo, patrón comando, excepciones y ficheros).

## Versiones

| Carpeta | Práctica |
|---|---|
| `SuperCars/` | Versión 1: juego base |
| `SuperCars_2/` | Versión 2: refactorización con herencia y comandos |
| `SuperCars_2_2/` | Versión 2 revisada |
| `SuperCars_3/` | Versión 3: excepciones, guardado y récords |

## Ejecutar

Abre la carpeta de la versión como proyecto en IntelliJ IDEA (incluye `.iml`) o compila desde terminal:

```bash
cd SuperCars_3
javac -d bin $(find src -name "*.java")
java -cp bin es.ucm.tp1.SuperCars
```
