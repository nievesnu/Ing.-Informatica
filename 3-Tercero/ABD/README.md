# ABD · Ampliación de Bases de Datos

**Curso:** 3º · **Año académico:** 2022-23 · **Lenguaje:** PHP y MySQL

Proyecto obligatorio de la asignatura: **The Wouuus**, una tienda web de vinilos con registro de usuarios, catálogo, destacados y formulario de contacto sobre una base de datos MySQL.

## Estructura

| Ruta | Qué hay |
|---|---|
| `index.php`, `vinilo.php`, `mostrarVinilos.php`, `destacados.php` | Catálogo y fichas de vinilos |
| `login.php`, `registro.php`, `logout.php` | Gestión de usuarios y sesiones |
| `contacto.php` | Formulario de contacto |
| `includes/` | Configuración (`config.php`), clases de la aplicación y plantillas |
| `mysql/` | Scripts SQL: base de datos, usuario, tablas y datos de ejemplo |
| `css/`, `img/` | Estilos e imágenes |

## Puesta en marcha

1. Crea la base de datos ejecutando en orden los scripts de `mysql/` (`00-createdb.sql` → `03-datos.sql`).
2. Revisa los datos de conexión en `includes/config.php`.
3. Arranca el servidor:

```bash
php -S localhost:8000
```
