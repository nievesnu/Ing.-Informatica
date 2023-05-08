<?php

namespace proyecto_abd;

require_once   __DIR__.'/includes/config.php';
use proyecto_abd\Cliente;
use proyecto_abd\Vinilos;

if (isset($_GET["id"])) {
    $id = $_GET["id"];
    $vinilo = Vinilos::buscarVinilos($id);
} else {
    // Si la ID no está definida, puedes mostrar un mensaje de error o redirigir al usuario a otra página.
    header("Location: error.php");
    exit();
}

$tituloPagina = 'Catálogo Vinilos';

$contenidoPrincipal = <<<EOS
    <div class="producto">
        <img alt="$vinilo->descripcion" src="img/id$id.jpg">
        <h4>$vinilo->titulo</h4>
        <h5>$vinilo->artista</h5>
        <h5>$vinilo->id_genero</h5>
        <p>$vinilo->descripcion</p>
        <p>$vinilo->genero</p>
        <p>$vinilo->valor €</p>
    </div>
EOS;

require(__DIR__.'/includes/plantillas/plantilla.php');
?>


