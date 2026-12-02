<?php

require_once __DIR__ . '/includes/config.php';

use proyecto_abd\FormRegistro as FormRegistro;

$tituloPagina = 'Registro';

$formReg = new FormRegistro();
$htmlForm = $formReg->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Registro a la Página Web</h1>
    $htmlForm;
EOS;

require(__DIR__ .'/includes/plantillas/plantilla.php');
?>