import paramiko
import telnetlib
import requests
import socket
import datetime


import concurrent.futures #Run multiple commands in parallel
import getpass #Securely take passwords and avoid showing them in the terminal.


# Función para guardar logs en archivo
def save_log(data):
    timestamp = datetime.datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
    filename = f"router_security_{timestamp}.log"
    with open(filename, "w", encoding="utf-8") as file:
        file.write(data)
    print(f"[✔] Configuration saved in: {filename}")

# Función para probar conexión a un puerto
def check_port(ip, port):
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.settimeout(2)
        return sock.connect_ex((ip, port)) == 0
        
# Función para ejecutar comando SSH en paralelo
def run_ssh_command(client, cmd):
    stdin, stdout, stderr = client.exec_command(cmd)
    return stdout.read().decode()

# Función para obtener configuración por SSH
def get_config_ssh(ip, username, password):
    try:
        client = paramiko.SSHClient()
        client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        client.connect(ip, username=username, password=password, timeout=5)

        commands = {
            "os_version": "show version",
            "encryption": "show crypto isakmp policy",
            "vpn": "show vpn-sessiondb summary",
            "upnp": "show upnp status",
            "login_attempts": "show aaa local user lockout",
            "wifi_security": "show wireless security",
            "users_permissions": "show running-config | include username",
            "network_interfaces": "show ip interface brief",
            "ssh_config": "show running-config | section ssh",
            "remote_access": "show running-config | include vty",
            "firewall_rules": "show access-lists",
            "open_ports": "show ip sockets",
            "security_logs": "show logging",
            "router_uptime": "show version | include uptime",
            "snmp_config": "show snmp community",
            "arp_table": "show ip arp",
            "mac_addresses": "show mac address-table",
            "nat_status": "show ip nat translations",
            "authentication_2fa": "show aaa authentication"
        }

        log_data = f"! Router Security Report\n! IP: {ip}\n! Fecha: {datetime.datetime.now()}\n\n"

        with concurrent.futures.ThreadPoolExecutor() as executor:
            results = executor.map(lambda cmd: run_ssh_command(client, cmd), commands.values())

        for key, output in zip(commands.keys(), results):
            log_data += f"! {key.upper()}:\n{output}\n\n"

        client.close()
        save_log(log_data)
    except paramiko.AuthenticationException:
        print("[✖] Authentication failed. Check credentials.")
    except paramiko.SSHException:
        print("[✖] SSH connection error. Ensure SSH is enabled on the router.")
    except socket.timeout:
        print("[✖] Connection timed out. Check IP and network connectivity.")
    except Exception as e:
        print(f"[✖] SSH Error: {e}")
        
# Función para leer el output dinamiucamente de Telnet
def read_telnet_output(tn):
    output = ""
    while True:
        data = tn.read_very_eager().decode("ascii")
        if not data:
            break
        output += data
    return output
    
# Función para obtener configuración por Telnet
def get_config_telnet(ip, username, password):
    try:
        tn = telnetlib.Telnet(ip, timeout=5)
        tn.read_until(b"Username: ")
        tn.write(username.encode("ascii") + b"\n")
        tn.read_until(b"Password: ")
        tn.write(password.encode("ascii") + b"\n")

        commands = [
            "show version",
            "show crypto isakmp policy",
            "show vpn-sessiondb summary",
            "show upnp status",
            "show aaa local user lockout",
            "show wireless security",
            "show running-config | include username",
            "show ip interface brief",
            "show running-config | section ssh",
            "show running-config | include vty",
            "show access-lists",
            "show ip sockets",
            "show logging",
            "show version | include uptime",
            "show snmp community",
            "show ip arp",
            "show mac address-table",
            "show ip nat translations",
            "show aaa authentication"
        ]

        log_data = f"! Router Security Report\n! IP: {ip}\n! Fecha: {datetime.datetime.now()}\n\n"

        for cmd in commands:
            tn.write(cmd.encode("ascii") + b"\n")
            output = read_telnet_output(tn)
            log_data += f"! {cmd.upper()}:\n{output}\n\n"

        tn.write(b"exit\n")
        save_log(log_data)
    except Exception as e:
        print(f"[✖] Error Telnet: {e}")

# Función para obtener configuración por API (Ejemplo: pfSense, UniFi)
def get_config_api(ip, username, password):
    try:
        url = f"https://{ip}/api/v1/config"
        response = requests.get(url, auth=(username, password), verify=False)
        if response.status_code == 200:
            save_log(response.text)
        else:
            print(f"[✖] API Error: Status Code {response.status_code}")
    except Exception as e:
        print(f"[✖] API Error: {e}")

# === Inicio del programa ===
print("🔹 Router Security Config Extractor 🔹")
router_ip = input("Enter the router IP: ")
router_user = input("Enter the username: ")
router_pass = getpass.getpass("Enter the password: ")

# Detectar protocolo disponible
if check_port(router_ip, 22):
    print("[✔] SSH available. Connecting...")
    get_config_ssh(router_ip, router_user, router_pass)
elif check_port(router_ip, 23):
    print("[✔] Telnet available. Connecting...")
    get_config_telnet(router_ip, router_user, router_pass)
elif check_port(router_ip, 443):
    print("[✔] API REST available. Connecting...")
    get_config_api(router_ip, router_user, router_pass)
else:
    print("[✖] Unable to connect to the router. Check ports and credentials.")
