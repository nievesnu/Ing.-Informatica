<!DOCTYPE html>
<html>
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
      if(isset($_SESSION['usuario'])) {
        $usuario = $_SESSION['usuario'];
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
            <li><a href="index.php">Inicio</a></li>
            <li><a href="destacados.php">Destacados</a></li>
          </ul>
        </nav>    		
    </div>
<main>
  <div id="page">
      <div class="post">
        <h2 class="title"><h2>Escuchamos lo que quieres decir</h2>
        <div class="entry">
          <p>Estimado/a cliente,</p>
          <p>En <strong>Thee Wouuus</strong> valoramos profundamente la satisfacción de nuestros usuarios.
            Si tiene alguna inquietud, desea darse de baja, ha experimentado algún problema con nuestro 
            servicio, ha recibido acoso o ha detectado algún error en nuestra página, le pedimos que se 
            ponga en contacto con nosotros para que podamos atender su solicitud de manera rápida y eficiente.</p>
          <p>Le invitamos a hacernos llegar sus comentarios, sugerencias y opiniones, ya que son 
            fundamentales para continuar mejorando nuestro trabajo y ofrecerle un servicio de calidad.</p>
          <p>Atentamente,</p>
          <p>El equipo de <strong>Thee Wouuus</strong></p>
        </div>
  
        <form class="" action="mailto:theewouuus@gmail.com" method="post">
          <div class="group">
            <input type="email" name="nickName" id="userEmail" class="field" required>
            <label for="userEmail" id="emailLabel">Email</label>
          </div>
  
          <div class="group">
            <input type="text" name="matter" class="field" required>
            <label for="matter" id="passwordLabel">Asunto</label>
          </div>
  
          <div class="group">
            <textarea name="text" rows="7" cols="64" placeholder="Tengo que decir: "></textarea>
          </div>
  
          <div class="group">
            <input type="submit" class
            ="button" value="Enviar">
          </div>
        </form>
      </div>
    </div>
  </main>
  <footer>
  <p>© 2023 The Wouuus. Todos los derechos reservados.</p>
  </footer>
</body>
</html>