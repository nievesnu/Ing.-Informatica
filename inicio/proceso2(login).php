<?php
if($_POST["pw2"] == $_POST["pw3"]){
	$db = mysqli_connect("localhost", "root", "", "usuarios");
	$sql = "INSERT INTO users VALUES ('".$_POST["user"]."', '".$_POST["pw2"]."')";
	mysqli_query($db, $sql);
	echo "Usuario agregado correctamente";
}
else echo "Las passwords no coinciden";

?>