<?php
session_start();
//require_once __DIR__.'config.php';
require_once '../config.php';

use es\ucm\fdi\abd\FormLogout as FormLogout;

$tituloPagina = "Logout";

$formLogout = new FormLogout();
$htmlForm = $formLogout->gestiona();

$contenidoPrincipal = <<<EOS
        <div class="contenedor">
       
        <p> Gracias por visitar nuestra web. Hasta pronto. </p>

        </div> 
    EOS;

?>