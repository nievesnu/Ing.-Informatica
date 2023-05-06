<?php
session_start();
require_once __DIR__.'config.php';
use FormularioLogout as FormularioLogout;

unset($_SESSION['login']);
unset($_SESSION['nombre']);
unset($_SESSION['ID']);

session_destroy();

header('Location: index.php');
exit();
?>