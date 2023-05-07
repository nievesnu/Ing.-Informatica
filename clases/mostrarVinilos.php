<?php

namespace es\ucm\fdi\abd;

require_once '../config.php';
use es\ucm\fdi\abd\Cliente;
use es\ucm\fdi\abd\Vinilos;

$tituloPagina = 'Catálogo Vinilos';
$vinilo = Vinilos::buscarVinilos($_GET["id"]);
$id = $vinilo["ID"];
$nombre = $vinilo["Nombre"];
$descripcion = $vinilo["Descripcion"];
$precio = $vinilo["Precio"];
$categoria = $vinilo["Categoria"];
$artista = $vinilo["Artista"];
$genero = $vinilo["Genero"];

$contenidoPrincipal = <<<EOS
    <div class="producto">
        <img alt="$descripcion" src="$imagen">
        <h4>$nombre</h4>
        <h5>$artista</h5>
        <h5>$categoria</h5>
        <p>$descripcion</p>
        <p>$genero</p>
        <p>$precio €</p>
    </div>
EOS;
?>

<!DOCTYPE html>
<html>
<head>
<link rel="stylesheet" type="text/css" href="css/estilo.css" />
<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
<title>$tituloPagina</title>
</head>

<body>
<img id="discos" src="img/id" .$id. ".jpg" alt="Abbey Road - 'The Beatles'" style="float: left; margin-right: 20px;">
    <div> $contenidoPrincipal; </div>
</body>