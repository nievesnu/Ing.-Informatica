<?php

namespace es\ucm\fdi\abd;

require_once 'config.php';
use es\ucm\fdi\abd\Cliente;
use es\ucm\fdi\abd\Vinilos;

$tituloPagina = 'Catálogo Vinilos';
$vinilo = Vinilos::mostrarProducto($_REQUEST["id"]);
$id = $vinilo["ID"];
$nombre = $vinilo["Nombre"];
$descripcion = $vinilo["Descripcion"];
$precio = $vinilo["Precio"];
$categoria = $vinilo["Categoria"];
$artista = $vinilo["Artista"];
$genero = $vinilo["Genero"];
$imagen = $vinilo["Imagen"];

$contenidoPrincipal = <<<EOS
    <div class="formularioValoracion-seccion">Ficha de producto</div>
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