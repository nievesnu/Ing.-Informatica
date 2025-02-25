from general import main, set_router_info
import subprocess
import re
import platform
import os

# Función para obtener la información del router automáticamente
def obtener_informacion_router():
    print("\n--- Información del Router (Detectada automáticamente) ---\n")
    info_router = {}

    # Tipo de dispositivos conectados (mediante ARP scan)
    try:
        dispositivos = subprocess.check_output("arp -a", shell=True).decode('utf-8')
    except Exception as e:
        dispositivos = f"Error al obtener dispositivos: {e}"
    info_router['dispositivos_conectados'] = dispositivos
    print(f"Dispositivos conectados: {dispositivos}")

    # Verificar si el router está abierto a internet
    try:
        resultado = subprocess.check_output("ping -c 1 8.8.8.8", shell=True).decode('utf-8')
        abierto_internet = "internet" if "1 received" in resultado else "interno"
    except Exception as e:
        abierto_internet = f"Error al verificar conexión: {e}"
    info_router['abierto_internet'] = abierto_internet
    print(f"Abierto a internet: {abierto_internet}")

    # Capacidad de carga con el ISP (usando ifconfig o ipconfig según SO)
    try:
        if platform.system().lower() == "windows":
            carga = subprocess.check_output("ipconfig", shell=True).decode('utf-8')
        else:
            carga = subprocess.check_output("ifconfig", shell=True).decode('utf-8')
    except Exception as e:
        carga = f"Error al obtener capacidad de carga: {e}"
    info_router['capacidad_carga'] = carga
    print(f"Capacidad de carga (estimada): {carga}")

    # Número de dispositivos conectados
    try:
        dispositivos_conectados = len(re.findall(r'\((\d+\.\d+\.\d+\.\d+)\)', dispositivos))
    except Exception as e:
        dispositivos_conectados = f"Error: {e}"
    info_router['num_dispositivos_conectados'] = dispositivos_conectados
    print(f"Dispositivos actualmente conectados: {dispositivos_conectados}")

    # Sistema operativo del router (probable Linux)
    try:
        sistema_operativo = platform.system() + " " + platform.release()
    except Exception as e:
        sistema_operativo = f"Error al detectar SO: {e}"
    info_router['sistema_operativo'] = sistema_operativo
    print(f"Sistema operativo del router: {sistema_operativo}")

    # Verificar si el firewall está activado (Linux: iptables, Windows: netsh)
    try:
        if platform.system().lower() == "windows":
            firewall = subprocess.check_output("netsh advfirewall show allprofiles", shell=True).decode('utf-8')
        else:
            firewall = subprocess.check_output("sudo iptables -L", shell=True).decode('utf-8')
        tiene_firewall = "Activado" if firewall else "Desactivado"
    except Exception as e:
        tiene_firewall = f"Error al verificar firewall: {e}"
    info_router['firewall'] = tiene_firewall
    print(f"Firewall: {tiene_firewall}\n")

    return info_router

def main_program():
    info_router = obtener_informacion_router()
    set_router_info(info_router)
    main()

if __name__ == "__main__":
    main_program()
