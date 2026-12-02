import scapy.all as scapy
from collections import Counter
import re
import dns.resolver
import socket
import time
import logging
import threading

# Variables globales para almacenar la información del router
router_info = {}

# Configurar logging
logging.basicConfig(filename='attack_detection.log', level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

# Configuración básica
THRESHOLD_DDOS = 1000  # Paquetes por segundo
PORT_SCAN_THRESHOLD = 100
DNS_SPOOF_KEYWORDS = ["facebook.com", "google.com"]

# Contador de paquetes y descubrimiento de hosts
packet_counts = Counter()
port_scan_counts = Counter()
active_hosts = set()

# Función para recibir la info del router
def set_router_info(info):
    global router_info
    router_info = info
    logging.info(f"Información del router recibida: {router_info}")

# Detección de ataques básicos
def detectar_ataques():
    print("\n--- Iniciando detección de ataques en el router ---\n")
    logging.info("Iniciando detección de ataques en el router")

    if router_info.get('abierto_internet') == "internet":
        print("El router está abierto a internet. Posibilidad de ataques externos.")
        logging.warning("El router está abierto a internet.")

    if router_info.get('firewall') == "Desactivado":
        print("El firewall está desactivado. El router es más vulnerable.")
        logging.warning("El firewall está desactivado.")

    num_dispositivos = router_info.get('num_dispositivos_conectados', 0)
    if isinstance(num_dispositivos, int) and num_dispositivos > 20:
        print(f"Hay muchos dispositivos conectados ({num_dispositivos}). Podría ser un ataque DDoS.")
        logging.warning(f"Posible ataque DDoS detectado: {num_dispositivos} dispositivos conectados.")

    dispositivos_conectados = router_info.get('dispositivos_conectados', '')
    if "00:00:00:00:00:00" in dispositivos_conectados:
        print("Dispositivo con MAC sospechosa detectado.")
        logging.warning("Dispositivo con MAC sospechosa detectado.")

# Detección de ataques en tráfico real
def detect_ddos(packet):
    if packet.haslayer(scapy.IP):
        src_ip = packet[scapy.IP].src
        packet_counts[src_ip] += 1
        if packet_counts[src_ip] > THRESHOLD_DDOS:
            logging.critical(f"[ALERTA] Posible ataque DDOS detectado desde {src_ip}")
            print(f"[ALERTA] Posible ataque DDOS detectado desde {src_ip}")

def detect_port_scan(packet):
    if packet.haslayer(scapy.TCP):
        src_ip = packet[scapy.IP].src
        dst_port = packet[scapy.TCP].dport
        port_scan_counts[(src_ip, dst_port)] += 1
        if len([port for (ip, port) in port_scan_counts if ip == src_ip]) > PORT_SCAN_THRESHOLD:
            logging.warning(f"[ALERTA] Posible escaneo de puertos desde {src_ip}")
            print(f"[ALERTA] Posible escaneo de puertos desde {src_ip}")

def detect_dns_spoof(packet):
    if packet.haslayer(scapy.DNS) and packet.haslayer(scapy.DNSRR):
        dns_name = packet[scapy.DNS].qd.qname.decode('utf-8') if packet[scapy.DNS].qd else ''
        if any(keyword in dns_name for keyword in DNS_SPOOF_KEYWORDS):
            logging.error(f"[ALERTA] Posible DNS Spoofing detectado: {dns_name}")
            print(f"[ALERTA] Posible ataque de DNS Spoofing detectado: {dns_name}")

def detect_brute_force(packet):
    if packet.haslayer(scapy.TCP) and packet[scapy.TCP].flags == 2:  # SYN flag
        src_ip = packet[scapy.IP].src
        dst_ip = packet[scapy.IP].dst
        logging.warning(f"[ALERTA] Posible ataque de fuerza bruta desde {src_ip} a {dst_ip}")
        print(f"[ALERTA] Posible ataque de fuerza bruta desde {src_ip} a {dst_ip}")

def detect_host_discovery(packet):
    if packet.haslayer(scapy.IP):
        src_ip = packet[scapy.IP].src
        if src_ip not in active_hosts:
            active_hosts.add(src_ip)
            logging.info(f"[INFO] Nuevo host detectado: {src_ip}")
            print(f"[INFO] Nuevo host detectado: {src_ip}")

# Diagnóstico DNS
def dns_check(domain):
    try:
        logging.info(f"Iniciando diagnóstico DNS para: {domain}")
        answers = dns.resolver.resolve(domain, 'A')
        ips = [ip.address for ip in answers]
        print(f"Direcciones IP (A): {ips}")
        logging.info(f"Direcciones IP (A): {ips}")
    except dns.resolver.NXDOMAIN:
        logging.error(f"El dominio {domain} no existe.")
    except Exception as e:
        logging.error(f"Error inesperado: {e}")

# Captura de tráfico en tiempo real
def handle_packet(packet):
    detect_ddos(packet)
    detect_port_scan(packet)
    detect_dns_spoof(packet)
    detect_brute_force(packet)
    detect_host_discovery(packet)

def main():
    detectar_ataques()
    domain = input("Ingrese el dominio a verificar (por ejemplo, example.com): ")
    dns_check(domain)
    print("Capturando tráfico en tiempo real...\n")
    scapy.sniff(prn=handle_packet, store=False)

if __name__ == "__main__":
    main()
