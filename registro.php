<?php
require_once 'includes/config.php';
use FormRegistro as FormRegistro;

$tituloPagina = 'Registro';

$formReg = new FormRegistro();
$htmlForm = $formReg->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Registro a la Página Web</h1>
    $htmlForm;
EOS;

?>