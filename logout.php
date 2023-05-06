<?php
session_start();
require_once __DIR__.'config.php';
use es\ucm\fdi\abd\FormuLogout as FormLogout;

$tituloPagina = "Logout";

$formLogout = new FormLogout();
$htmlForm = $formLogout->gestiona();

$contenidoPrincipal = <<<EOS
        <div class="contenedor">
       
        <p> Gracias por visitar nuestra web. Hasta pronto. </p>

        </div> 
    EOS;

?>