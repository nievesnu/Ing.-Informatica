<!DOCTYPE html>
<html lang='es'>
<head>
    <meta charset="UTF-8">
    <title>The Wouuus</title>
    <link rel="stylesheet" href="css/estilo.css">
</head>
<body>
<?php
      $usuario = "desconocido";
      $link_login = "login.php";
      $link_registro = "registro.php";
      if(isset($_SESSION['nombre'])) {
        $usuario = $_SESSION['nombre'];
        $link_login = "logout.php";
        $link_registro = "#";
      }
    ?>
    <header>
        <img id="logo" src="img/logo.jpg" alt="The Wouuus">
        <h1>The Wouuus</h1>
        <div class="saludo">
          <?php echo "Usuario " . $usuario . "."; ?>
          <a href="<?php echo $link_login; ?>">
            <?php if($usuario == "desconocido") echo "Iniciar sesión"; else echo "Cerrar sesión"; ?>
          </a>
          |
          <a href="<?php echo $link_registro; ?>">
            <?php if($usuario == "desconocido") echo "Registrarse"; else echo "Editar perfil"; ?>
          </a>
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