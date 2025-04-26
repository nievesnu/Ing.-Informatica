# Loader and Dataset Generator for Vulnerabilities and Secure Configurations

import json
import random
from typing import final
import paramiko
import time
import re
from pathlib import Path

# Constants
VULN_PROBABILITY = 1  # 10% chance to pick a vulnerability
MIN_CHANGES = 3
MAX_CHANGES = 3
REPEAT_GENERATIONS = 1  # Number of dataset entries to generate


def load_jsonl(filepath):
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
    vulnerabilities = load_jsonl(vuln_path)
    secure_changes = load_jsonl(secure_path)
    return vulnerabilities, secure_changes


def select_entry(vulnerabilities, secure_changes, vuln_probability=VULN_PROBABILITY):
    if random.random() < vuln_probability:
        return random.choice(vulnerabilities), "vulnerable"
    else:
        return random.choice(secure_changes), "secure"


def deploy_configuration(commands, chan):
    try:
        for cmd in commands:
            chan.send(f"{cmd}\n")
            if cmd.strip().lower().startswith("no username"):
                time.sleep(0.6)
                chan.send("\n")
            time.sleep(0.6)
        print("Configuration deployed successfully.")
    except Exception as e:
        print(f"Command execution failed: {e}")


def retrieve_running_config(chan):# Now works
    config_output = ""
    try:
        #print()
        print(chan.recv(65000).decode('utf-8'))
        
        chan.send("show running-config\n")
        time.sleep(1)

        output = ""
        start_time = time.time()
        while True:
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
    lines = output.splitlines()
    clean_lines = []
    capture = False
    for line in lines:
        if 'Current configuration' in line or line.strip().startswith('!') or line.strip().startswith('version'):
            capture = True
        if capture:
            if line.strip() == 'end':
                break
            clean_lines.append(line)
    return "\n".join(clean_lines)


def save_dataset_entry(input_text, output_text, dataset_path):
    entry = {
        "instruction": "Analyze the security vulnerabilities on this router's configuration.",
        "input": input_text,
        "output": output_text
    }
    with dataset_path.open("a", encoding="utf-8") as f:
        f.write(json.dumps(entry) + "\n")


def randomize_placeholders(commands, output_text): # TODO arreglar para que funcionen bien las sustituciones para eliminar el comando
    ip_pattern = re.compile(r'\*\.\*\.\*\.\*')
    number_pattern = re.compile(r'\*')

    random_ip = f"{random.randint(10, 250)}.{random.randint(0, 255)}.{random.randint(0, 255)}.{random.randint(1, 254)}"
    random_number = str(random.randint(1, 65535))

    randomized_commands = []
    for cmd in commands:
        cmd = ip_pattern.sub(random_ip, cmd)
        cmd = number_pattern.sub(random_number, cmd)
        randomized_commands.append(cmd)

        # print(cmd) TODO

    randomized_output = ip_pattern.sub(random_ip, output_text)
    randomized_output = number_pattern.sub(random_number, randomized_output)

    return randomized_commands, randomized_output


if __name__ == "__main__":
    vuln_file = "vulnerabilities.jsonl"
    secure_file = "nice_changes.jsonl"
    dataset_output_path = Path("generated_dataset.jsonl")

    hostname = "10.10.20.48"
    username = "developer"
    password = "C1sco12345"
    enable_password = "C1sco12345"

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

            for _ in range(number_of_changes):
                entry, label = select_entry(vulnerabilities, secure_changes)

                apply_cmds = entry["commands_to_apply"]
                revert_cmds = entry["commands_to_revert"]
                expected_output = entry.get("expected_model_output", "")

                if label == "secure":
                    apply_cmds, expected_output = randomize_placeholders(apply_cmds, expected_output)
                    revert_cmds, _ = randomize_placeholders(revert_cmds, expected_output)

                collected_apply.extend(apply_cmds)
                collected_revert.extend(revert_cmds)

                if label == "vulnerable":
                    expected_outputs.append(expected_output)

            final_commands_to_apply = [cmd for cmd in collected_apply]

            # print(final_commands_to_apply)

            final_commands_to_revert = [cmd for cmd in collected_revert]
            # print(final_commands_to_revert)
            deploy_configuration(final_commands_to_apply, chan)
            #if chan.recv_ready():
                # print("WTF is going on here\n" + str(chan.recv(9999)) + "\n") # Shows any trouble during command executions
            router_config = retrieve_running_config(chan)

            if expected_outputs:
                final_expected_output = "\n".join(expected_outputs)
                final_expected_output = "We found some errors on your code, let's fix them!\n" + final_expected_output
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
