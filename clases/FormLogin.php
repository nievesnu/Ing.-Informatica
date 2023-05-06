<?php

namespace es\ucm\fdi\abd;

use es\ucm\fdi\abd\Aplicacion as Aplicacion;
use es\ucm\fdi\abd\Formulario as Formulario;
use es\ucm\fdi\abd\Cliente as Cliente;

class FormularioLogin extends Formulario {

    public function __construct() {
        parent::__construct('formLogin', ['urlRedireccion' => 'index.php']);
    }
    
    protected function generaCamposFormulario(&$datos)
    {
        // Se reutiliza el nombre de usuario introducido previamente o se deja en blanco
        $nombreCliente = $datos['nombreCliente'] ?? '';

        // Se generan los mensajes de error si existen.
        $htmlErroresGlobales = self::generaListaErroresGlobales($this->errores);
        $erroresCampos = self::generaErroresCampos(['nombre', 'password'], $this->errores, 'span', array('class' => 'error'));

        // Se genera el HTML asociado a los campos del formulario y los mensajes de error.
        $html = <<<EOF
        $htmlErroresGlobales
        <fieldset>
            <legend>Usuario y contraseña</legend>
            <div>
                <label for="nombre">Nombre de usuario:</label>
                <input id="nombre" type="text" name="nombre" value="$nombre" />
                {$erroresCampos['nombre']}
            </div>
            <div>
                <label for="password">Password:</label>
                <input id="password" type="password" name="password" />
                {$erroresCampos['password']}
            </div>
            <div>
                <button type="submit" name="login">Entrar</button>
            </div>
        </fieldset>
        EOF;
        return $html;
    }

    protected function procesaFormulario(&$datos)
    {
        $this->errores = [];

        $nombreCliente = trim($datos['nombre'] ?? '');
        $nombreCliente = filter_var($nombre, FILTER_SANITIZE_FULL_SPECIAL_CHARS);

        if ( ! $nombreCliente || empty($nombre) ) {
            $this->errores['nombre'] = 'El nombre de usuario no puede estar vacío';
        }
        
        $password = trim($datos['password'] ?? '');
        $password = filter_var($password, FILTER_SANITIZE_FULL_SPECIAL_CHARS);

        if ( ! $password || empty($password) ) {
            $this->errores['password'] = 'La contraseña no puede estar vacía.';
        }
        
        if (count($this->errores) === 0) {
            $Cliente = Cliente::login($nombre, $password);
        
            if (!$Cliente) {
                $this->errores[] = "El usuario o el password no coinciden";
            } else {
                $_SESSION['login'] = true;
                $_SESSION['nombre'] = $cliente->getNombre();
                $_SESSION['id_cliente'] = $cliente->getID();
                $_SESSION['email'] = $cliente->getEmail();
                $_SESSION['password'] = $cliente->getPassword(); 
                $_SESSION['telefono'] = $cliente->getTelefono();
                $_SESSION['direccion'] = $cliente->getDireccion();
            }
        }
    }
}
