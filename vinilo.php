<?php

require_once __DIR__ . '/includes/config.php';

use proyecto_abd\Vinilos;

$tituloPagina = "Vista de Vinilos";

$vinilo = Vinilos::buscarVinilos($_GET["id"]);

if ($vinilo != null) {
    $id = $vinilo->getId();
    $titulo = $this->getTitulo();
    $artista = $this->getartista();
    $genero = $this->getGenerp();
    $id_genero = $this->getID_genero();
    $descripcion = $this->getDescripcion();
    $precio = $this->getValor();

    $contenidoPrincipal = <<<EOF
    <div class="producto">
        <img alt="$descripcion" src="$imagen">
        <h4>$nombre</h4>
        <h5>$categoria</h5>
        <p>$descripcion</p>
        <p>$precio €</p>
        <p>Quedan $stock</p>

        <form method="post" action="agregarCarrito.php">
            <input type="hidden" name="id" value="$id">
            <button type="submit" class="btn btn-primary">Añadir al carrito</button>
        </form>
    </div>
    EOF;

} else {
    $contenidoPrincipal =<<<EOF
        <h4>Producto no visible</h4>
        <p>Ha ocurrido un problema y no le podemos mostrar la información del producto</p>
    EOF;
}


require('/includes/plantillas/plantilla.php');

?>
