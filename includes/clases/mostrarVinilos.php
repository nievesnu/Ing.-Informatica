<?php

namespace proyecto_abd;

require_once   __DIR__.'../../config.php';
use proyecto_abd\Cliente;
use proyecto_abd\Vinilos;

if (isset($_GET["id"])) {
    $vinilo = Vinilos::buscarVinilos($_GET["id"]);
} else {
    // Si la ID no está definida, puedes mostrar un mensaje de error o redirigir al usuario a otra página.
    header("Location: error.php");
    exit();
}

$tituloPagina = 'Catálogo Vinilos';

$contenidoPrincipal = <<<EOS
    <div class="producto">
        <img alt="$descripcion" src="img/id<?= htmlspecialchars(intval($id), ENT_QUOTES) ?>.jpg">
        <h4><?= htmlspecialchars($vinilo->titulo, ENT_QUOTES) ?></h4>
        <h5><?= htmlspecialchars($vinilo->artista, ENT_QUOTES) ?></h5>
        <h5><?= htmlspecialchars($vinilo->id_genero, ENT_QUOTES) ?></h5>
        <p><?= htmlspecialchars($vinilo->descripcion, ENT_QUOTES) ?></p>
        <p><?= htmlspecialchars($vinilo->genero, ENT_QUOTES) ?></p>
        <p><?= htmlspecialchars($vinilo->valor, ENT_QUOTES) ?> €</p>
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
