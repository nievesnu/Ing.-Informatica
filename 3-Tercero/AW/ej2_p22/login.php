<html>
    <head>
        <link rel="stylesheet" type="text/css" href="estilo.css" />
        <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
        <title>Login</title>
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
					<h1>Inicio de Sesión </h1>
					<p>Introduzca los datos de la forma especificada</p>
					<form action="procesarlogin.php" method="post">
						Nombre de usuario: <input type="text" name="username"><br>
						Contraseña: <input type="text" name="password"><br>
					<input type="submit" value="Enviar">
					</form>
				</article>
			</main>
			<?php require ("pie.php");	?>
		</div>
    </body>
</html>