import paramiko
import telnetlib
import requests
import socket
import datetime

# Función para guardar logs
def save_log(data):
    timestamp = datetime.datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
    filename = f"router_config_{timestamp}.log"
    with open(filename, "w", encoding="utf-8") as file:
        file.write(data)
    print(f"[✔] Configuración guardada en: {filename}")

# Función para probar conexión al puerto
def check_port(ip, port):
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.settimeout(2)
        return sock.connect_ex((ip, port)) == 0

# Conexión por SSH
def get_config_ssh(ip, username, password):
    try:
        client = paramiko.SSHClient()
        client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        client.connect(ip, username=username, password=password, timeout=5)
        stdin, stdout, stderr = client.exec_command("show running-config")  # Comando para Cisco, MikroTik
        output = stdout.read().decode()
        client.close()
        save_log(output)
    except Exception as e:
        print(f"[✖] Error SSH: {e}")

# Conexión por Telnet
def get_config_telnet(ip, username, password):
    try:
        tn = telnetlib.Telnet(ip, timeout=5)
        tn.read_until(b"Username: ")
        tn.write(username.encode("ascii") + b"\n")
        tn.read_until(b"Password: ")
        tn.write(password.encode("ascii") + b"\n")
        tn.write(b"show running-config\n")
        tn.write(b"exit\n")
        output = tn.read_all().decode("ascii")
        save_log(output)
    except Exception as e:
        print(f"[✖] Error Telnet: {e}")

# Conexión por API REST (Ejemplo para pfSense, UniFi)
def get_config_api(ip, username, password):
    try:
        url = f"https://{ip}/api/v1/config"
        response = requests.get(url, auth=(username, password), verify=False)
        if response.status_code == 200:
            save_log(response.text)
        else:
            print(f"[✖] Error API: Código {response.status_code}")
    except Exception as e:
        print(f"[✖] Error API: {e}")

# === Inicio del programa ===
print("🔹 Router Security Config Extractor 🔹")
router_ip = input("Ingrese la IP del router: ")
router_user = input("Ingrese el usuario: ")
router_pass = input("Ingrese la contraseña: ")

# Detectar protocolo disponible
if check_port(router_ip, 22):
    print("[✔] SSH disponible. Conectando...")
    get_config_ssh(router_ip, router_user, router_pass)
elif check_port(router_ip, 23):
    print("[✔] Telnet disponible. Conectando...")
    get_config_telnet(router_ip, router_user, router_pass)
elif check_port(router_ip, 443):
    print("[✔] API REST disponible. Conectando...")
    get_config_api(router_ip, router_user, router_pass)
else:
    print("[✖] No se pudo conectar al router. Verifique los puertos y credenciales.")
