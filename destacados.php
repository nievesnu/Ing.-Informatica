<?php
session_start(); // Inicia la sesión

if(isset($_SESSION['username'])){ // Comprueba si hay una sesión iniciada
    $username = $_SESSION['username']; // Obtiene el nombre de usuario de la sesión
    $hola = "Hola, " . $username . ". <a href='logout.php'>Cerrar sesión</a>"; // Crea el mensaje de saludo con el nombre de usuario y un enlace para cerrar sesión
} else {
    $hola = "Usuario desconocido. <a href='login.php'>Iniciar sesión</a>"; // Si no hay una sesión iniciada, muestra un mensaje de bienvenida y un enlace para iniciar sesión
}
?>
<!DOCTYPE html>
<html>
<head>
    <link rel="stylesheet" type="text/css" href="css/estilo.css" />
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
    <title>Portada</title>
</head>
<body>
    <div id="contenedor">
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

        <nav id="sidebarIzq">
            <h3>Indice</h3>
            <ul>
                <li><a href="index.php">Inicio</a></li>
                <li><a href="contacto.php">Contacto</a></li>
            </ul>
        </nav>
        <main>
            <h1>Inicio</h1>
                <form action="mostrarVinilos.php" method="get">
                    <span>Seleccione un género:</span>
                    <select name="contenido" id="genero">
                        <option value="rock">Rock</option>
                        <option value="pop">Pop</option>
                        <option value="grunge">Grunge</option>
                    </select>
                    <button type="submit" name="filtro" value="genero">mostrar por genero</button>
                </form>
                <br>
                <form action="mostrarVinilos.php" method="get">
                    <span>Artista:</span>
                    <input type="text" name="contenido" id="artista">
                    <button type="submit" name="filtro" value="artista">Mostrar Vinilos</button>
                </form>
                <br>
                <form action="mostrarVinilos.php" method="get">
                    <span>Título:</span>
                    <input type="text" name="contenido" id="titulo">
                    
                    <button type="submit" name="filtro" value="titulo">Mostrar Vinilos</button>
                </form>
                <br>
                <form action="mostrarVinilos.php" method="get">
                    <span>Año de lanzamiento:</span>
                    <select name="contenido" id="anio">
                        <option value="1969">1969</option>
                        <option value="1996">1996</option>
                        <option value="2006">2006</option>
                    </select>
                    
                    <button type="submit" name="filtro" value="anio_lanzamiento">Mostrar Vinilos</button>
                </form>


            <section id="destacados">
                <h2>Productos destacados</h2>
                <ul>              
                    <a href="mostrarVinilos.php?filtro=id_vinilo&contenido=1" style="display: flex; align-items: center;">  
                        <img id="discos" src="img/id1.jpg" alt="Abbey Road - 'The Beatles'" style="float: left; margin-right: 20px;">
                        
                        <div style="float: left;">
                            <h3>Abbey Road - 'The Beatles'</h3>
                                <div class="precio">
                                    <p>20€</p>
                                </div>
                        </div>
                    </a>         

                    <a href="mostrarVinilos.php?filtro=id_vinilo&contenido=2" style="display: flex; align-items: center;">
                        <img id="discos" src="img/id2.jpg" alt="Agila - 'Extremoduro'" style="float: left; margin-right: 20px;">
                        <div style="float: left;">
                            <h3>Agila - 'Extremoduro'</h3>
                            <div class="precio">
                                <p>25€</p>
                            </div>
                        </div>
                    </a>
                        
                    
                    <a href="mostrarVinilos.php?filtro=id_vinilo&contenido=3" style="display: flex; align-items: center;">
                        <img id="discos" src="img/id3.jpg" alt="BSO High School Musical - 'HSM Cast'" style="float: left; margin-right: 20px;">
                        <div style="float: left;">
                            <h3>BSO High School Musical - 'HSM Cast'</h3>
                            <div class="precio">
                                <p>17.90€</p>
                            </div>
                        </div>
                    </a>                   
                </ul>
            </section>
        </main>
    </div> <!-- Fin del contenedor -->
</body>
</html>