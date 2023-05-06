<?php
require_once 'includes/config.php';
use FormularioRegistro as FormularioRegistro;

$tituloPagina = 'Registro';

$formReg = new FormularioRegistro();
$htmlForm = $formReg->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Registro a la Página Web</h1>
    $htmlForm;
EOS;

?>