<html>
	<head>
		<link rel="stylesheet" type="text/css" href="estilo.css" />
		<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
		<title>Logout</title>
	</head>
	<body>
        <div id="contenedor">
			<?php
				session_start();

				require("cabecera.php");
				require ("sidebarIzq.php");
				require ("sidebarDer.php");	
			?>
			<main>
				<article>
					<?php
						// Destruir las variables de sesión
						unset($_SESSION['login']);
						unset($_SESSION['nombre']);
						unset($_SESSION['esAdmin']);

						// Destruir la sesión
						session_destroy();

						// Mostrar un mensaje de despedida al usuario
						echo "Gracias por visitar nuestra web. Hasta pronto.";
					?>
				</article>
			</main>			
			<?php require ("pie.php"); ?>
		</div> <!-- Fin del contenedor -->	
    </body>
</html>