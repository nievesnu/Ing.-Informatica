<?php

namespace proyecto_abd;

require_once __DIR__ . '/includes/config.php';
use proyecto_abd\Cliente;
use proyecto_abd\Vinilos;

if (isset($_GET["id"])) {
    $vinilo = Vinilos::buscarVinilos($_GET["id"]);
    $id = $vinilo["ID"];
    $nombre = $vinilo["Nombre"];
    $descripcion = $vinilo["Descripcion"];
    $precio = $vinilo["Precio"];
    $categoria = $vinilo["Categoria"];
    $artista = $vinilo["Artista"];
    $genero = $vinilo["Genero"];
} else {
    // Si la ID no está definida, puedes mostrar un mensaje de error o redirigir al usuario a otra página.
    header("Location: error.php");
    exit();
}

$tituloPagina = 'Catálogo Vinilos';

$contenidoPrincipal = <<<EOS
    <div class="producto">
        <img alt="$descripcion" src="img/id<?= htmlspecialchars(intval($id), ENT_QUOTES) ?>.jpg">
        <h4><?= htmlspecialchars($nombre, ENT_QUOTES) ?></h4>
        <h5><?= htmlspecialchars($artista, ENT_QUOTES) ?></h5>
        <h5><?= htmlspecialchars($categoria, ENT_QUOTES) ?></h5>
        <p><?= htmlspecialchars($descripcion, ENT_QUOTES) ?></p>
        <p><?= htmlspecialchars($genero, ENT_QUOTES) ?></p>
        <p><?= htmlspecialchars($precio, ENT_QUOTES) ?> €</p>
    </div>
EOS;

?>

<!DOCTYPE html>
<html>
<head>
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
    <title><?= htmlspecialchars($tituloPagina, ENT_QUOTES) ?></title>
    <link rel="stylesheet" type="text/css" href="css/estilo.css" />
</head>

<body>
    <img id="discos" src="img/id<?= htmlspecialchars(intval($id), ENT_QUOTES) ?>.jpg" alt="<?= htmlspecialchars($nombre, ENT_QUOTES) ?> - <?= htmlspecialchars($artista, ENT_QUOTES) ?>" style="float: left; margin-right: 20px;">
    <div><?= $contenidoPrincipal ?></div>
</body>
</html>
