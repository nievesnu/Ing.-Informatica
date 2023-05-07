<?php

//require_once __DIR__.'config.php';
require_once '../config.php';

use es\ucm\fdi\abd\FormLogin as FormLogin;

$tituloPagina = 'Login';

$formLogin = new FormLogin();
$htmlFormLogin = $formLogin->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Acceso al sistema</h1>
    $htmlFormLogin
EOS;
?>