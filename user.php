<?php

//Inicio del procesamiento
session_start();

?>
<!DOCTYPE html>
<html>
<head>
<link rel="stylesheet" type="text/css" href="css/estilo.css" />
<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
<title>Contenido</title>
</head>

<body>
<?php
      // Conexión a la base de datos
      $servername = "localhost";
      $username = "tu_usuario";
      $password = "tu_contraseña";
      $dbname = "tu_base_de_datos";

  //    $conn = new mysqli($servername, $username, $password, $dbname);
  //    if ($conn->connect_error) {
  //      die("Conexión fallida: " . $conn->connect_error);
  //    }

      // Consulta a la base de datos
      $user_id = 1; // ID del usuario
      $sql = "SELECT nombre, apellidos, correo, titulo, artista, calificacion FROM discos_comprados WHERE user_id = $user_id";
      $result = $conn->query($sql);
?>	  

<div id="contenedor">

<main>
<nav id="sidebarIzq">
		<h3>Indice</h3>
		<ul>
			/*<li><a href="inicio.html">Inicio</a></li>*/
			<li><a href="user.php">Usuario</a></li>
		</ul>
	</nav>
	<article>
	<?php
		if (!isset($_SESSION['login'])) {
			echo "<h1>Usuario no registrado!</h1>";
			echo "<p>Debes iniciar sesión para ver el contenido..</p>";
		} else {
	?>
	<h1>Usuario</h1>
		<section id="personal">
			<h2>Area personal</h2>
			<!DOCTYPE html>

   <?php
      // Conexión a la base de datos
      $servername = "localhost";
      $username = "tu_usuario";
      $password = "tu_contraseña";
      $dbname = "tu_base_de_datos";

      $conn = new mysqli($servername, $username, $password, $dbname);
      if ($conn->connect_error) {
        die("Conexión fallida: " . $conn->connect_error);
      }

      // Consulta a la base de datos
      $user_id = 1; // ID del usuario
      $sql = "SELECT nombre, apellidos, correo, titulo, artista, calificacion FROM discos_comprados WHERE user_id = $user_id";
      $result = $conn->query($sql);

      // Mostrar los datos del usuario y los discos comprados
      if ($result->num_rows > 0) {
        $row = $result->fetch_assoc();
        echo "<h2>Datos personales</h2>";
        echo "<p>Nombre: " . $row["nombre"] . "</p>";
        echo "<p>Apellidos: " . $row["apellidos"] . "</p>";
        echo "<p>Correo electrónico: " . $row["correo"] . "</p>";

        echo "<h2>Discos comprados</h2>";
        echo "<table>";
        echo "<tr><th>Título del disco</th><th>Artista</th><th>Calificación</th></tr>";
        // Mostrar cada disco comprado
        while($row = $result->fetch_assoc()) {
          echo "<tr><td>" . $row["titulo"] . "</td><td>" . $row["artista"] . "</td><td>" . $row["calificacion"] . "</td></tr>";
        }
        echo "</table>";
      } else {
        echo "El usuario no ha comprado ningún disco.";
      }

      $conn->close();
    ?>

	<?php
		}
	?>
	</article>
</main>

</div>

</body>
</html>