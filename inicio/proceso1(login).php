<html>
<body>
<?php

$db = mysqli_connect("localhost", "root", "", "usuarios");
if($db){
$data = $_POST['usuario'];
$sql = "SELECT * FROM users WHERE Usuario='$data'";

$consulta = mysqli_query($db, $sql);
$existe = false;

$fila = mysqli_fetch_assoc($consulta);			
while($fila != NULL && !$existe){
	if($fila['password'] == $_POST["pw"]) $existe = true;
	$fila = mysqli_fetch_assoc($consulta);
}


	if($existe) echo "Acceso corrrecto";
	else{
		?>
		<form action="proceso2(login).php" method="post">
		<fieldset>

		Nombre: <input type="text" name="user"><br>
		Password: <input type="password" name="pw2"><br>
		Repite password: <input type="password" name="pw3">

		</fieldset>

		<input type="submit" name="enviar">
		</form>
		<?php
	}
}
mysqli_close($db);

?>
</body>
</html>