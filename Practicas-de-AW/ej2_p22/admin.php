<html>
	<head>
		<link rel="stylesheet" type="text/css" href="estilo.css" />
		<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
		<title>Admin</title>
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
						if (isset($_SESSION['esAdmin']) && $_SESSION['esAdmin'] == true) {
							// Mostrar consola de administración
							echo ("
							<h1>Consola de Administración</h1>
							<p>Bienvenido al panel de administración de la web.</p>
							<p>Desde aquí puedes gestionar el contenido y los usuarios de la web.</p>
							");
						} else {
							// Acceso denegado
							echo ("<h1>Acceso denegado</h1>
							<p>Lo siento, no tienes permisos para acceder a la consola de administración.</p>
							");
						}
					?>
				</article>
			</main>			
			<?php require ("pie.php"); ?>
		</div> <!-- Fin del contenedor -->	
	</body>
</html>