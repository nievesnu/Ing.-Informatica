<html>
	<head>
		<link rel="stylesheet" type="text/css" href="estilo.css" />
		<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
		<title>Cabecera</title>
	</head>
	<header>
		<h1>Mi gran página web</h1>
			<div class="saludo">
				<?php
					if (isset($_SESSION['login'])) {
						echo "Bienvenido, ".$_SESSION['nombre'].". ";
						echo "<a href='logout.php'>Cerrar sesión</a>";
					} else {
						echo "Usuario desconocido. ";
						echo "<a href='login.php'>Login</a>";
					}
				?>
			</div>
	</header>
</html>