import os
# Configuration deployment on a router CISCO

import json
import random
from typing import final
import paramiko
import time
import re
from pathlib import Path

# Constants
VULN_PROBABILITY = 0  # chance to pick a vulnerability
MIN_CHANGES = 5 # Minimum changes made on each config
MAX_CHANGES = 15 # Maximum changes made on each config (avoids infinite times proccessing)
REPEAT_GENERATIONS = 10  #Entries to generate

def load_jsonl(filepath):
    # Loads entries from a .jsonl file, put the file in the same directory and have fun
    entries = []
    path = Path(filepath)
    if not path.exists():
        raise FileNotFoundError(f"File not found: {filepath}")
    with path.open("r", encoding="utf-8") as f:
        for line in f:
            if line.strip():
                entries.append(json.loads(line))
    return entries

def load_all_data(vuln_path, secure_path):
    # Loads vulnerability and secure configuration datasets. Its important to maintain the end and configure terminal commands on the JSONL for the script to work
    vulnerabilities = load_jsonl(vuln_path)
    secure_changes = load_jsonl(secure_path)
    return vulnerabilities, secure_changes

def select_entry(vulnerabilities, secure_changes, vuln_probability=VULN_PROBABILITY):
    # Randomly selects either a vulnerability or a secure change.
    # TODO I want to change this so it selects a random number of secure configurations, then a random number to start (between 1 and the number of secure changes)
    # and then keep going in order, before adding a change not vulnerable, we check the vuln probability, it should be very low

    if random.random() < vuln_probability:
        return random.choice(vulnerabilities), "vulnerable"
    else:
        return random.choice(secure_changes), "secure"

def deploy_configuration(commands, chan):
    # Sends a list of configuration commands to the router. 
    try:
        for cmd in commands:
            chan.send(f"{cmd}\n")
            if cmd.strip().lower().startswith("no username"):
                time.sleep(0.4)
                chan.send("\n")#confirma eliminacion de usuario 

            time.sleep(0.4)
        print("Configuration deployed successfully.")
        chan.send("\n")
        print(chan.recv(65000).decode('utf-8')) #empties the receiving buffer
        #chan.recv(65000)
    except Exception as e:
        print(f"Command execution failed: {e}")

def retrieve_running_config(chan):
    # Retrieves the running configuration from the router.
    config_output = ""
    try:
        print(chan.recv(65000).decode('utf-8'))#empties the receiving buffer, probably not needed, because it is cleaned on the deployment
        #chan.recv(65000)
        chan.send("show running-config\n")
        time.sleep(1)
        start_time = time.time()
        output = ""
        while True:
            if time.time() - start_time > 30:  # 30 second timeout
                raise TimeoutError("Timeout retrieving running-config")
            chunk = chan.recv(4096).decode('utf-8')
            output += chunk
            if any(line.strip() == "end" for line in chunk.splitlines()):
                break
            time.sleep(0.2)

        config_output = clean_router_output(output)
    except Exception as e:
        print(f"Retrieval failed: {e}")
    return config_output

def clean_router_output(output):
    # Cleans router CLI output to extract configuration. This function should not do anything if it was previously cleand with recv, 
    # but it is better to make sure that it is completely correct to avoid checking each entry on the dataset
    lines = output.splitlines()
    clean_lines = []
    capture = False
    for line in lines:
        if 'Current configuration' in line or line.strip().startswith('!') or line.strip().startswith('version'): # We search for the first line starting with Version
            capture = True
        if capture:
            if line.strip() == 'end': # we stop in line "end"
                break
            clean_lines.append(line)
    return "\n".join(clean_lines)

def save_dataset_entry(input_text, output_text, dataset_path):
    # Saves a dataset entry into a .jsonl file.
    entry = {
        "instruction": "Analyze the security vulnerabilities on this router's configuration.",
        "input": input_text,
        "output": output_text
    }
    with dataset_path.open("a", encoding="utf-8") as f:
        f.write(json.dumps(entry) + "\n")

def randomize_placeholders(commands, output_text, random_ip=None, random_number=None):
    # Randomizes placeholders based on command context.
    ip_pattern = re.compile(r'\*\.\*\.\*\.\*')
    number_pattern = re.compile(r'\*')

    randomized_commands = []
    for cmd in commands:
        cmd_random_ip = random_ip or f"{random.randint(10, 250)}.{random.randint(0, 255)}.{random.randint(0, 255)}.{random.randint(1, 254)}"

        if "line vty" in cmd:
            cmd_random_number = str(random.randint(0, 15))
        elif "ip ssh version" in cmd:
            # cmd_random_number = str(random.choice([1, 2])) # this is useless, the cat8000kv doesn't let change the ssh version, even if it was allowed, the secure version is 2...
            cmd_random_number = 2
        else:
            cmd_random_number = random_number or str(random.randint(1, 65535))

        cmd = ip_pattern.sub(cmd_random_ip, cmd)
        cmd = number_pattern.sub(cmd_random_number, cmd)
        randomized_commands.append(cmd)

    randomized_output = ip_pattern.sub(random_ip or "10.0.0.1", output_text)
    randomized_output = number_pattern.sub(random_number or "1", randomized_output)

    return randomized_commands, randomized_output

def generate_acl_entry(acl_name="SECURE_ACL"):
    # Generates a realistic random ACL entry and its revert command.
    rule_number = random.randint(1000, 4999)

    def random_ip():
        return f"{random.randint(1, 223)}.{random.randint(0, 255)}.{random.randint(0, 255)}.{random.randint(1, 254)}"

    src_ip = random_ip()
    dst_ip = random_ip()

    wildcard_masks = {
        "host": "0.0.0.0",
        "subnet_24": "0.0.0.255",
        "subnet_16": "0.0.255.255",
        "subnet_8": "0.255.255.255"
    }

    src_type = random.choice(["host", "subnet_24", "subnet_16"])
    dst_type = random.choice(["host", "subnet_24", "subnet_16"])

    src_wildcard = wildcard_masks[src_type]
    dst_wildcard = wildcard_masks[dst_type]

    apply_commands = [
        "configure terminal",
        f"ip access-list extended {acl_name}",
        f"{rule_number} permit ip {src_ip} {src_wildcard} {dst_ip} {dst_wildcard}",
        "end"
    ]

    revert_commands = [
        "configure terminal",
        f"ip access-list extended {acl_name}",
        f"no {rule_number}",
        "end"
    ]

    return apply_commands, revert_commands

if __name__ == "__main__":
    vuln_file = "vulnerabilities.jsonl"
    secure_file = "nice_changes.jsonl"
    dataset_output_path = Path("generated_dataset.jsonl")

    hostname = os.environ.get("ROUTER_HOST", "10.10.20.48")
    username = os.environ.get("ROUTER_USER", "developer")
    password = os.environ.get("ROUTER_PASSWORD", "")
    enable_password = os.environ.get("ROUTER_SECRET", "")

    try:
        vulnerabilities, secure_changes = load_all_data(vuln_file, secure_file)
        print(f"Loaded {len(vulnerabilities)} vulnerabilities.")
        print(f"Loaded {len(secure_changes)} secure changes.")

        client = paramiko.SSHClient()
        client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        client.connect(hostname, username=username, password=password, look_for_keys=False, allow_agent=False)
        chan = client.invoke_shell()
        time.sleep(1)
        chan.recv(9999)
        chan.send("terminal length 0\n")
        time.sleep(0.3)

        for generation in range(REPEAT_GENERATIONS):
            print(f"\nGenerating sample {generation + 1}...")

            number_of_changes = random.randint(MIN_CHANGES, MAX_CHANGES)
            collected_apply = []
            collected_revert = []
            expected_outputs = []

            random_ip = f"{random.randint(10, 250)}.{random.randint(0, 255)}.{random.randint(0, 255)}.{random.randint(1, 254)}"
            random_number = str(random.randint(1, 65535))

            for _ in range(number_of_changes):
                entry, label = select_entry(vulnerabilities, secure_changes)

                apply_cmds = entry["commands_to_apply"]
                revert_cmds = entry["commands_to_revert"]
                expected_output = entry.get("expected_model_output", "")

                if label == "secure":
                    apply_cmds, expected_output = randomize_placeholders(apply_cmds, expected_output, random_ip, random_number)
                    revert_cmds, _ = randomize_placeholders(revert_cmds, expected_output, random_ip, random_number)

                collected_apply.extend(apply_cmds)
                collected_revert.extend(revert_cmds)

                if label == "vulnerable":
                    expected_outputs.append(expected_output)

            final_commands_to_apply = [cmd for cmd in collected_apply]
            final_commands_to_revert = [cmd for cmd in collected_revert]

            deploy_configuration(final_commands_to_apply, chan)
            router_config = retrieve_running_config(chan)

            if expected_outputs:
                final_expected_output = "We found some errors on your code, let's fix them!\n" + "\n".join(expected_outputs)
            else:
                final_expected_output = "No vulnerabilities detected in applied configuration, congratulations!"

            save_dataset_entry(router_config, final_expected_output, dataset_output_path)
            deploy_configuration(final_commands_to_revert, chan)

            collected_apply.clear()
            collected_revert.clear()
            expected_outputs.clear()

        chan.close() 
        client.close()

    except Exception as e:
        print(f"Error: {e}")
