import dns.resolver
import socket
import time


def dns_check(domain): #add more dns record types such as CNAME SRV...
    try:
        print(f"\nIniciando diagnóstico DNS para: {domain}\n")

        # Resolver la IP del dominio
        start = time.time()
        answers = dns.resolver.resolve(domain, 'A')
        end = time.time()
        response_time = round((end - start) * 1000, 2)

        ips = [ip.address for ip in answers] #handle from here potential exceptions for unexpected answer formats
        print(f"Direcciones IP (A): {ips}")
        print(f"Tiempo de respuesta: {response_time} ms")

        # Verificar registros AAAA (IPv6)
        try:
            answers = dns.resolver.resolve(domain, 'AAAA')
            ipv6s = [ip.address for ip in answers]
            print(f"Direcciones IPv6 (AAAA): {ipv6s}")
        except dns.resolver.NoAnswer:
            print("Sin registros AAAA disponibles.")

        # Verificar registros MX
        try:
            answers = dns.resolver.resolve(domain, 'MX')
            mx_records = sorted([(r.preference, r.exchange.to_text()) for r in answers])
            print("Registros MX:")
            for pref, exch in mx_records:
                print(f" - {exch} (Prioridad: {pref})")
        except dns.resolver.NoAnswer:
            print("Sin registros MX disponibles.")

        # Verificar registros NS
        try:
            answers = dns.resolver.resolve(domain, 'NS')
            ns_records = [ns.to_text() for ns in answers]
            print("Servidores de nombres (NS):", ns_records)
        except dns.resolver.NoAnswer:
            print("Sin registros NS disponibles.")

        # Verificar registros TXT
        try:
            answers = dns.resolver.resolve(domain, 'TXT')
            txt_records = [txt.strings for txt in answers]
            print("Registros TXT:")
            for txt in txt_records:
                print(f" - {b''.join(txt).decode()}")
        except dns.resolver.NoAnswer:
            print("Sin registros TXT disponibles.")

        # Comparar IP con socket
        try:
            socket_ips = socket.gethostbyname_ex(domain)[2] #good practice to log discrepancies between DNS and SOCKET resolutions for debugging
            if set(ips) != set(socket_ips):
                print(f"¡Advertencia! Discrepancia entre DNS y socket: {socket_ips}")
        except socket.gaierror:
            print("Error al resolver el dominio con socket.")

        print("\nAnálisis DNS finalizado.")

    except dns.resolver.NXDOMAIN:
        print(f"El dominio {domain} no existe.")
    except dns.resolver.Timeout:
        print(f"Tiempo de espera excedido al consultar {domain}.")
    except dns.resolver.NoNameservers:
        print(f"No se encontraron servidores DNS para {domain}.")
    except Exception as e:
        print(f"Error inesperado: {e}")


domain = input("Ingrese el dominio a verificar (por ejemplo, example.com): ") #consider validating the domain input to avoid invalid domain names
dns_check(domain)
