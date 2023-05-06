<?php
require_once 'config.php';
use es\ucm\fdi\abd\Vinilo;

$tituloPagina = "Vista de Vinilos";

$vinilo = Vinilo::mostrarInformacion($_REQUEST["id"]);
if ($vinilo != null) {
    $id = $vinilo->getId();
    $titulo = $vinilo->getTitulo();
    $artista = $vinilo->getartista();
    $genero = $vinilo->getGenerp();
    $id_genero = $vinilo->getID_genero();
    $descripcion = $vinilo->getDescripcion();
    $precio = $vinilo->getValor();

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
