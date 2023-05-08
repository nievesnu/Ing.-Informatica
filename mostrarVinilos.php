<?php

namespace proyecto_abd;

require_once   __DIR__.'/includes/config.php';
use proyecto_abd\Cliente;
use proyecto_abd\Vinilos;

if (!(isset($_GET["filtro"]) &&  isset($_GET['contenido']))) {
    header("Location: error.php");
    exit();
}

$vinilos = [];
$filtro = $_GET['filtro'];
$contenido = $_GET['contenido'];

$html = "";

$vinilos = Vinilos :: buscarVariosVinilos($filtro, $contenido);

foreach ($vinilos as $vinilo){
    $datos =  <<<EOS
        <div class="producto">
        <img alt="$vinilo->descripcion" src="img/id$vinilo->id.jpg">
        <h4>$vinilo->titulo</h4>
        <h5>$vinilo->artista</h5>
        <h5>$vinilo->id_genero</h5>
        <p>$vinilo->descripcion</p>
        <p>$vinilo->genero</p>
        <p>$vinilo->valor €</p>
        </div>
    EOS;
    $html =$html . $datos;
}




$tituloPagina = 'Catálogo Vinilos';

$contenidoPrincipal = $html;

require(__DIR__.'/includes/plantillas/plantilla.php');
?>


