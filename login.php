<?php
require_once __DIR__."config.php";
use es\ucm\fdi\abd\FormularioLogin as FormularioLogin;

$tituloPagina = 'Login';

$formLogin = new FormularioLogin();
$htmlFormLogin = $formLogin->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Acceso al sistema</h1>
    $htmlFormLogin
EOS;
?>