import subprocess
import telnetlib
import time
import datetime
import getpass
import os

# Ask the user for router details
router_ip = input("Enter the router IP address: ")
username = input("Enter the router username: ")
password = getpass.getpass("Enter the router password: ")  # Hides password input
connection_method = input("Enter connection method (ssh/telnet): ").strip().lower()

# Log file name with timestamp
log_file = f"router_logs_{datetime.datetime.now().strftime('%Y-%m-%d_%H-%M-%S')}.txt"

# Security-related commands
commands = [
    "show running-config",  # Full router configuration
    "show ip interface brief",  # Active interfaces and IP addresses
    "show version",  # Firmware and hardware information
    "show users",  # Connected users
    "show access-lists",  # Firewall access lists
    "show ip route",  # Configured routes
    "show ssh",  # SSH service status
    "show firewall",  # Firewall rules (if available)
    "show nat translations",  # NAT (Network Address Translation) details
]

# Function to save logs
def save_log(data):
    with open(log_file, "a", encoding="utf-8") as file:
        file.write(data + "\n")
    print("[✅] Data saved in logs.")

# Function to connect via SSH using Plink
def connect_ssh(ip, username, password):
    try:
        plink_command = f'plink -ssh {username}@{ip} -pw {password}'
        
        log_data = "\n--- ROUTER CONFIGURATION ---\n"
        
        for command in commands:
            print(f"Executing: {command}")
            result = subprocess.run(f'{plink_command} "{command}"', shell=True, capture_output=True, text=True)
            output = result.stdout
            log_data += f"\n[{command}]\n{output}\n"
        
        save_log(log_data)
    
    except Exception as e:
        print(f"[❌] SSH Error (Plink): {e}")

# Function to connect via Telnet
def connect_telnet(ip, username, password):
    try:
        tn = telnetlib.Telnet(ip, 23, timeout=10)
        print("[🔐] Connected via Telnet.")

        tn.read_until(b"login: ")
        tn.write(username.encode("ascii") + b"\n")
        tn.read_until(b"Password: ")
        tn.write(password.encode("ascii") + b"\n")

        log_data = "\n--- ROUTER CONFIGURATION ---\n"
        for command in commands:
            tn.write(command.encode("ascii") + b"\n")
            time.sleep(2)
            output = tn.read_very_eager().decode("utf-8")
            log_data += f"\n[{command}]\n{output}\n"

        tn.close()
        save_log(log_data)

    except Exception as e:
        print(f"[❌] Telnet Error: {e}")

# Execute connection based on user input
if connection_method == "ssh":
    connect_ssh(router_ip, username, password)
elif connection_method == "telnet":
    connect_telnet(router_ip, username, password)
else:
    print("[❌] Invalid connection method. Please enter 'ssh' or 'telnet'.")
