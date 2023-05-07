<!DOCTYPE html>
<html lang='es'>
<head>
    <meta charset="UTF-8">
    <title>The Wouuus</title>
    <link rel="stylesheet" href="css/estilo.css">
</head>
<body>
  <header>
        <img id="logo" src="img/logo.jpg" alt="The Wouuus">
        <h1>The Wouuus</h1>
        <div class="saludo">
          Usuario desconocido. <a href="login.php">Iniciar sesión</a> | <a href="registro.php">Registrarse</a>
        </div>
  </header>
  <div id="contenedor">
    <nav id="sidebarIzq">
          <h2>Navegación</h2>
          <ul>
            <li><a href="contacto.php">Contacto</a></li>
            <li><a href="destacados.php">Destacados</a></li>
          </ul>
    </nav>
    <main> 
      <?= $contenidoPrincipal ?>
    </main>
  </div>
</body>
</html>