<!DOCTYPE html>
<html lang='es'>
<head>
	<meta charset="UTF-8">
	<link rel="stylesheet" type="text/css" href="<?php echo RUTA_CSS ?>/estilo.css" />
	<title><?= $tituloPagina ?></title>
</head>
<body>
<div id="contenedor">

<header>
      <img id="logo" src="img/logo.jpg" alt="The Wouuus">
      <h1>The Wouuus</h1>
      <div class="saludo">
        Usuario desconocido. <a href="login.php">Iniciar sesión</a> | <a href="registro.php">Registrarse</a>
      </div>
</header>

<?= $contenidoPrincipal ?>

<nav id="sidebarIzq">
        <h2>Navegación</h2>
        <ul>
          <li><a href="contacto.php">Contacto</a></li>
          <li><a href="destacados.php">Destacados</a></li>
        </ul>
</nav>

<footer>
	<p> Todos los derechos reservados</p>
</footer>

</div>
</body>
</html>