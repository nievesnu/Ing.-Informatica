<?php
session_start();
require_once __DIR__.'config.php';
use es\ucm\fdi\abd\FormularioLogout as FormularioLogout;

$tituloPagina = "Logout";

$formLogout = new FormularioLogout();
$htmlForm = $formLogout->gestiona();

$contenidoPrincipal = <<<EOS
        <div class="contenedor">
       
        <p> Gracias por visitar nuestra web. Hasta pronto. </p>

        </div> 
    EOS;

?>