# DAIMOS TOOL
## progam.py

@añadir donde se pone en marcha este programa y donde se ejecuta y como + dependencias como requirements.txt

### DNS
Se verificará:
- Resolución correcta del dominio.
- Comparación entre servidores DNS para detectar inconsistencias.
- Verificación de registros comunes (A, AAAA, MX, NS, TXT).
- Tiempo de respuesta y posibles errores.
- 
El script usa las bibliotecas dns.resolver, socket y time.
Además hay un sistema de logs que registra todas las acciones y resultados en el archivo dns_diagnostic.log, incluyendo errores, advertencias y detalles relevantes del análisis DNS.

### Sig-ataq
