import scapy.all as scapy
from collections import Counter
import re
import dns.resolver
import socket
import time
import logging

# Configurar logging
logging.basicConfig(filename='dns_diagnostic.log', level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

# Configuración básica
THRESHOLD_DDOS = 1000  # Paquetes por segundo
PORT_SCAN_THRESHOLD = 100
DNS_SPOOF_KEYWORDS = ["facebook.com", "google.com"]

# Contador de paquetes y descubrimiento de hosts
packet_counts = Counter()
port_scan_counts = Counter()
active_hosts = set()

# Detección de DDOS y escaneo de puertos

def detect_ddos(packet):
    if packet.haslayer(scapy.IP):
        src_ip = packet[scapy.IP].src
        packet_counts[src_ip] += 1
        if packet_counts[src_ip] > THRESHOLD_DDOS:
            print(f"[ALERTA] Posible ataque DDOS detectado desde {src_ip}")


def detect_port_scan(packet):
    if packet.haslayer(scapy.TCP):
        src_ip = packet[scapy.IP].src
        dst_port = packet[scapy.TCP].dport
        port_scan_counts[(src_ip, dst_port)] += 1
        if len([port for (ip, port) in port_scan_counts if ip == src_ip]) > PORT_SCAN_THRESHOLD:
            print(f"[ALERTA] Posible escaneo de puertos sigiloso desde {src_ip}")


# Detección de DNS Spoofing

def detect_dns_spoof(packet):
    if packet.haslayer(scapy.DNS) and packet.haslayer(scapy.DNSRR):
        dns_name = packet[scapy.DNS].qd.qname.decode('utf-8')
        if any(keyword in dns_name for keyword in DNS_SPOOF_KEYWORDS):
            print(f"[ALERTA] Posible ataque de DNS Spoofing detectado: {dns_name}")


# Detección de fuerza bruta

def detect_brute_force(packet):
    if packet.haslayer(scapy.TCP) and packet[scapy.TCP].flags == 'S':
        src_ip = packet[scapy.IP].src
        dst_ip = packet[scapy.IP].dst
        print(f"[ALERTA] Posible ataque de fuerza bruta desde {src_ip} a {dst_ip}")


# Detección de descubrimiento de hosts (modo sigiloso)

def detect_host_discovery(packet):
    if packet.haslayer(scapy.IP):
        src_ip = packet[scapy.IP].src
        if src_ip not in active_hosts:
            active_hosts.add(src_ip)
            print(f"[INFO] Nuevo host detectado: {src_ip}")


# Diagnóstico DNS

def dns_check(domain):
    try:
        logging.info(f"Iniciando diagnóstico DNS para: {domain}")
        print(f"\nIniciando diagnóstico DNS para: {domain}\n")

        # Resolver la IP del dominio
        start = time.time()
        answers = dns.resolver.resolve(domain, 'A')
        end = time.time()
        response_time = round((end - start) * 1000, 2)

        ips = [ip.address for ip in answers]
        print(f"Direcciones IP (A): {ips}")
        print(f"Tiempo de respuesta: {response_time} ms")
        logging.info(f"Direcciones IP (A): {ips} - Tiempo de respuesta: {response_time} ms")

        print("\nAnálisis DNS finalizado.")
        logging.info("Análisis DNS finalizado.")

    except dns.resolver.NXDOMAIN:
        print(f"El dominio {domain} no existe.")
        logging.error(f"El dominio {domain} no existe.")
    except Exception as e:
        print(f"Error inesperado: {e}")
        logging.error(f"Error inesperado: {e}")


# Función principal para capturar tráfico en tiempo real

def main():
    print("Iniciando monitor de seguridad para el router...")
    domain = input("Ingrese el dominio a verificar (por ejemplo, example.com): ")
    dns_check(domain)
    print("Capturando tráfico en tiempo real...\n")
    scapy.sniff(prn=lambda packet: [
        detect_ddos(packet),
        detect_port_scan(packet),
        detect_dns_spoof(packet),
        detect_brute_force(packet),
        detect_host_discovery(packet)
    ], store=False)


if __name__ == "__main__":
    main()
