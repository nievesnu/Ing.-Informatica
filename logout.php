<?php
session_start();

require_once __DIR__ . '/includes/config.php';

use proyecto_abd\FormLogout as FormLogout;

$tituloPagina = "Logout";

$formLogout = new FormLogout();
$htmlForm = $formLogout->gestiona();

$contenidoPrincipal = <<<EOS
        <div class="contenedor">
       
        <p> Gracias por visitar nuestra web. Hasta pronto. </p>

        </div> 
    EOS;

    require(__DIR__ .'/includes/plantillas/plantilla.php');
?>