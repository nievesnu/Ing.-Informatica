<?php

require_once __DIR__ . '/includes/config.php';

use proyecto_abd\FormLogin as FormLogin;

$tituloPagina = 'Login';

$formLogin = new FormLogin();
$htmlFormLogin = $formLogin->gestiona();

$contenidoPrincipal=<<<EOS
    <h1>Acceso al sistema</h1>
    $htmlFormLogin
EOS;

require(__DIR__ .'/includes/plantillas/plantilla.php');
?>