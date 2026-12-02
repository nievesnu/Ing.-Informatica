# TFG · DAIMOS

**Curso:** 4º · **Año académico:** 2024-25 · **Lenguaje:** Python

Trabajo de Fin de Grado: herramienta de diagnóstico de seguridad para **routers Cisco (IOS / IOS XE)**. Se conecta por SSH al router, analiza su configuración y el tráfico de red, y genera un dataset de configuraciones vulnerables y seguras para entrenar un modelo de lenguaje que detecte fallos de seguridad.

## Componentes

| Archivo | Función |
|---|---|
| `main.py` | Punto de entrada: detecta automáticamente información de la red y del router (dispositivos por ARP, salida a internet, interfaces) y lanza el análisis |
| `general.py` | Detección de ataques sobre el tráfico capturado (DDoS, escaneo de puertos, DNS spoofing, fuerza bruta, descubrimiento de hosts) y comprobación DNS |
| `dns.py` | Diagnóstico DNS: resolución, registros A, AAAA, MX, NS y TXT, comparación entre servidores y tiempos de respuesta. Registra los resultados en `dns_diagnostic.log` |
| `getRouterConfig.py` | Obtiene la configuración del router por SSH con Netmiko |
| `dataset-creator/TFG.py` | Genera el dataset: aplica cambios vulnerables o seguros al router, recoge la *running-config* resultante y la guarda como ejemplo de entrenamiento |

## Datos

| Archivo | Contenido |
|---|---|
| `dataset-creator/vulnerabilities.jsonl` | Catálogo de configuraciones vulnerables |
| `dataset-creator/nice_changes.jsonl` | Cambios de configuración seguros |
| `dataset-creator/generated_dataset.jsonl` | Muestra del dataset generado (formato instrucción / entrada / salida) |
| `datos/vulnerability_*.jsonl` | 100 vulnerabilidades con sus comandos de aplicación, reversión y salida esperada |
| `dataset-creator/limitaciones-router.txt` | Limitaciones encontradas en el router de pruebas |

## Requisitos

- Python 3.
- Dependencias: `pip install netmiko paramiko scapy dnspython`.
- Router Cisco con IOS o IOS XE y SSH habilitado (puerto 22). Las pruebas se hicieron con un router de **Cisco DevNet Sandbox**.
- Para la captura de tráfico de `general.py` hacen falta permisos de administrador.

## Configuración

Los datos de conexión al router se leen de variables de entorno, no del código:

```bash
export ROUTER_HOST=10.10.20.48
export ROUTER_USER=developer
export ROUTER_PASSWORD=...
export ROUTER_SECRET=...      # contraseña de enable
```

En Windows (PowerShell): `$env:ROUTER_PASSWORD="..."`.

## Uso

```bash
python main.py                          # análisis del router y del tráfico
python dns.py                           # solo diagnóstico DNS
cd dataset-creator && python TFG.py     # generación del dataset
```

## Licencia

[CC0 1.0](LICENSE)
