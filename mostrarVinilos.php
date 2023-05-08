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
        <p> ID de Género: $vinilo->id_genero </p>
        <p> Descripción del vinilo: $vinilo->descripcion</p>
        <p>Género: $vinilo->genero</p>
        <p>Precio: $vinilo->valor €</p>
    </div>

    <div>
        <button>Añadir al carrito</button>
        <button>Pedir prestado</button>
    </div>

EOS;

require(__DIR__.'/includes/plantillas/plantilla.php');
?>


