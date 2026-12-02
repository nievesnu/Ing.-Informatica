import os
from netmiko import ConnectHandler
import datetime

# Define the router connection details
device = {
    'device_type': 'cisco_ios',  # Cisco device type
    'host': os.environ.get('ROUTER_HOST', '10.10.20.48'),  # IP address of the router
    'username': os.environ.get('ROUTER_USER', 'developer'),  # SSH username
    'password': os.environ.get('ROUTER_PASSWORD', ''),  # SSH password
    'secret': os.environ.get('ROUTER_SECRET', ''),  # Enable password (if required)
}

# Connect to the router
connection = ConnectHandler(**device)

# Enter enable mode if needed
connection.enable()

# Define the commands to be executed
commands = {
    "Operating System Version": "show version",
    "VPN Configuration": "show running-config | include vpn",
    "UPnP Service Status": "show running-config | include miniupnpd",
    "Max Login Attempts Before Lockout": "show running-config | include aaa",
    "WiFi Security Type": "show running-config | include wpa",
    "Users and Permissions": "show running-config | include username",
    "Active Network Interfaces": "show ip interface brief",
    "SSH Configuration": "show ip ssh",
    "Remote Access Status": "show running-config | include line vty",
    "Firewall Rules (ACLs)": "show ip access-list"
}

# Create a timestamp for the log file
timestamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")

# Define the log file path
log_file = f"router_log_{timestamp}.log"

# Open the log file and write the collected data
with open(log_file, 'w') as log:
    log.write(f"===== Router Security Log =====\n")
    log.write(f"Timestamp: {timestamp}\n\n")

    # Execute each command and log the output
    for title, cmd in commands.items():
        log.write(f"{title}:\n")
        output = connection.send_command(cmd)
        log.write(f"{output}\n\n")
    
    log.write("Log saved successfully.")

# Disconnect from the router
connection.disconnect()

print(f"Log has been saved to: {log_file}")
