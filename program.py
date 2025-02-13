import dns.resolver
import socket
import time
import logging

# Configurar logging
logging.basicConfig(filename='dns_diagnostic.log', level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')


def dns_check(domain): #add more dns record types such as CNAME SRV...
   try:
        logging.info(f"Iniciando diagnóstico DNS para: {domain}")
        print(f"\nIniciando diagnóstico DNS para: {domain}\n")

        # Resolver la IP del dominio
        start = time.time()
        answers = dns.resolver.resolve(domain, 'A')
        end = time.time()
        response_time = round((end - start) * 1000, 2)

        ips = [ip.address for ip in answers] #handle from here potential exceptions for unexpected answer formats
        print(f"Direcciones IP (A): {ips}")
        print(f"Tiempo de respuesta: {response_time} ms")
        logging.info(f"Direcciones IP (A): {ips} - Tiempo de respuesta: {response_time} ms")

       # Verificar registros AAAA (IPv6)
        try:
            answers = dns.resolver.resolve(domain, 'AAAA')
            ipv6s = [ip.address for ip in answers]
            print(f"Direcciones IPv6 (AAAA): {ipv6s}")
            logging.info(f"Direcciones IPv6 (AAAA): {ipv6s}")
        except dns.resolver.NoAnswer:
            print("Sin registros AAAA disponibles.")
            logging.info("Sin registros AAAA disponibles.")

        # Verificar registros MX
        try:
            answers = dns.resolver.resolve(domain, 'MX')
            mx_records = sorted([(r.preference, r.exchange.to_text()) for r in answers])
            print("Registros MX:")
            logging.info("Registros MX:")
            for pref, exch in mx_records:
                print(f" - {exch} (Prioridad: {pref})")
                logging.info(f" - {exch} (Prioridad: {pref})")
        except dns.resolver.NoAnswer:
            print("Sin registros MX disponibles.")
            logging.info("Sin registros MX disponibles.")

        # Verificar registros NS
        try:
            answers = dns.resolver.resolve(domain, 'NS')
            ns_records = [ns.to_text() for ns in answers]
            print("Servidores de nombres (NS):", ns_records)
            logging.info(f"Servidores de nombres (NS): {ns_records}")
        except dns.resolver.NoAnswer:
            print("Sin registros NS disponibles.")
            logging.info("Sin registros NS disponibles.")

        # Verificar registros TXT
        try:
            answers = dns.resolver.resolve(domain, 'TXT')
            txt_records = [txt.strings for txt in answers]
            print("Registros TXT:")
            logging.info("Registros TXT:")
            for txt in txt_records:
                txt_str = b''.join(txt).decode()
                print(f" - {txt_str}")
                logging.info(f" - {txt_str}")
        except dns.resolver.NoAnswer:
            print("Sin registros TXT disponibles.")
            logging.info("Sin registros TXT disponibles.")

        # Comparar IP con socket
        try:
            socket_ips = socket.gethostbyname_ex(domain)[2] #good practice to log discrepancies between DNS and SOCKET resolutions for debugging
            if set(ips) != set(socket_ips):
                discrepancy = f"¡Advertencia! Discrepancia entre DNS y socket: {socket_ips}"
                print(discrepancy)
                logging.warning(discrepancy)
        except socket.gaierror:
            print("Error al resolver el dominio con socket.")
            logging.error("Error al resolver el dominio con socket.")

        print("\nAnálisis DNS finalizado.")
        logging.info("Análisis DNS finalizado.")

    except dns.resolver.NXDOMAIN:
        error_msg = f"El dominio {domain} no existe."
        print(error_msg)
        logging.error(error_msg)
    except dns.resolver.Timeout:
        error_msg = f"Tiempo de espera excedido al consultar {domain}."
        print(error_msg)
        logging.error(error_msg)
    except dns.resolver.NoNameservers:
        error_msg = f"No se encontraron servidores DNS para {domain}."
        print(error_msg)
        logging.error(error_msg)
    except Exception as e:
        error_msg = f"Error inesperado: {e}"
        print(error_msg)
        logging.error(error_msg)


domain = input("Ingrese el dominio a verificar (por ejemplo, example.com): ") #consider validating the domain input to avoid invalid domain names
dns_check(domain)
