<?php
	// Inicio de sesión
	session_start();
	// Recibir los datos del formulario de login
	$username = htmlspecialchars(trim(strip_tags($_REQUEST["username"])));
    $password = htmlspecialchars(trim(strip_tags($_REQUEST["password"])));

	// Comprobar si los datos del usuario son válidos
	if ($username == "user" && $password == "userpass") {
		// Usuario válido
		$_SESSION['login'] = true;
		$_SESSION['nombre'] = "Usuario";
	} elseif ($username == "admin" && $password == "adminpass") {
		// Usuario administrador válido
		$_SESSION['login'] = true;
		$_SESSION['nombre'] = "Administrador";
		$_SESSION['esAdmin'] = true;
	}
?>

<html>
	<head>
		<link rel="stylesheet" type="text/css" href="estilo.css" />
		<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
	</head>
	<body>
		<div id="contenedor">
			<?php
				require("cabecera.php");
				require ("sidebarIzq.php");
				require ("sidebarDer.php");
			?>
			<main>
				<article>
				<?php
					if (!isset($_SESSION["login"])){
						echo("
						<h1>Error de inicio de sesión</h1>
						<p>Hay un error en la contraseña o el nombre de usuario.</p>
						<a href='index.php'><button type='button' >Volver al inicio</button></a>
						");
					}else{
						// Mostrar la bienvenida y el menú
						echo("
						<h1>Bienvenido, " . $_SESSION['nombre'] . "</h1>
						<p>Por favor, utilice el menú de la izquierda para navegar.</p>
						");
					}
				?>
				</article>
			</main>
			<?php require ("pie.php"); ?>
		</div>
	</body>
</html>