<?php
namespace proyecto_abd;

use proyecto_abd\Aplicacion as Aplicacion;
use proyecto_abd\Formulario as Formulario;
use proyecto_abd\Cliente as Cliente;

class FormRegistro extends Formulario {

    public function __construct() {
      parent::__construct('formRegistro', ['urlRedireccion' => 'index.php']);    
    }

    protected function generaCamposFormulario(&$datos){
        $email = $datos['email'] ?? '';
        $nombre = $datos['nombre'] ?? '';
        $direccion = $datos['direccion'] ?? '';
        $telefono = $datos['telefono'] ?? '';
        $password = $datos['password'] ?? '';


        // Se generan los mensajes de error si existen.
        $htmlErroresGlobales = self::generaListaErroresGlobales($this->errores);
        $erroresCampos = self::generaErroresCampos(['email', 'nombre',  'direccion', 'telefono', 'password'],
                                             $this->errores, 'span', array('class' => 'error'));

        $html = <<<EOF
        $htmlErroresGlobales
        <fieldset>
            <legend>Datos para el registro</legend>
            
            
            <div>
                <label for="nombre">Nombre:</label>
                <input id="nombre" type="text" name="nombre" value="$nombre" />
                {$erroresCampos['nombre']}
            </div>

            <div>
                <label for="direccion">Dirección:</label>
                <input id="direccion" type="text" name="direccion" value="$direccion" />
                {$erroresCampos['direccion']}
            </div>

            <div>
                <label for="telefono">Teléfono:</label>
                <input id="telefono" type="text" name="telefono" value="$telefono" />
                {$erroresCampos['telefono']}
            </div> 

            <div>
                <label for="email">Correo: </label>
                <input id="email" type="text" name="email" value="$email" />
                {$erroresCampos['email']}
            </div>


            <div>
                <label for="password">Password:</label>
                <input id="password" type="password" name="password" value="$password"/>
                {$erroresCampos['password']}
            </div>

            <div>
                <button type="submit" name="registro">Registrar</button>
            </div>
        </fieldset>
        EOF;
        return $html;
    }
    

    protected function procesaFormulario(&$datos){
        $this->errores = [];

        $nombre = trim($datos['nombre'] ?? '');
        $nombre = filter_var($nombre, FILTER_SANITIZE_FULL_SPECIAL_CHARS);
        if ( ! $nombre || mb_strlen($nombre) < 5) {
            $this->errores['nombre'] = 'El nombre tiene que tener una longitud de al menos 5 caracteres.';
        }

        $direccion = trim($datos['direccion'] ?? '');
        $direccion = filter_var($direccion, FILTER_SANITIZE_FULL_SPECIAL_CHARS);
        if ( ! $direccion || empty($direccion) ) {
            $this->errores['direccion'] = 'La dirección no puede estar vacía.';
        }

        $telefono = trim($datos['telefono'] ?? '');
        $telefono = filter_var($telefono, FILTER_SANITIZE_FULL_SPECIAL_CHARS);
        if ( ! $telefono || empty($telefono) ) {
            $this->errores['telefono'] = 'El código portal no puede estar vacío.';
        }

        $email = trim($datos['email'] ?? '');
        $email = filter_var($email, FILTER_SANITIZE_FULL_SPECIAL_CHARS);
        if ( ! $email || empty($email) ) {
            $this->errores['email'] = 'El correo electrónico no puede estar vacío.';
        }

        $password = trim($datos['password'] ?? '');
        $password = filter_var($password, FILTER_SANITIZE_FULL_SPECIAL_CHARS);
        if ( ! $password || mb_strlen($password) < 5 ) {
            $this->errores['password'] = 'La contraseña tiene que tener una longitud de al menos 5 caracteres.';
        }
       

        if (count($this->errores) === 0) {

            $cliente = Cliente::buscaClienteporNombre($nombre);
            if($cliente){
                $this->errores[] = "El cliente ya existe";
            }
            else{
                $cliente = Cliente::crea($nombre, $direccion, $telefono, $email, $password);
    
                $_SESSION['login']=true;
                $_SESSION['nombre'] = $cliente->getNombre();
                $_SESSION['direccion'] = $cliente->getDireccion();
                $_SESSION['telefono'] = $cliente->getTelefono();
                $_SESSION['email'] = $cliente->getEmail();
                $_SESSION['id_cliente'] = $cliente->getID();
                $_SESSION['password'] = $cliente->getPassword(); 
                
            }
        }
    }

    //Este código pertenece al bitbucket que nos ha aportado el profesor de la asignatura Aplicaciones Web Javier Agapito.
    //Los diferentes creadores de los scripts utilizados están reconocidos encima de sus correspondientes scripts
    /**
     * Check $_FILES[][name]
     *
     * @param (string) $filename - Uploaded file name.
     * @author Yousef Ismaeil Cliprz
     * @See http://php.net/manual/es/function.move-uploaded-file.php#111412
     */
    private static function check_file_uploaded_name($filename){
        return (bool) ((mb_ereg_match('/^[0-9A-Z-_\.]+$/i', $filename) === 1) ? true : false);
    }

    /**
     * Sanitize $_FILES[][name]. Remove anything which isn't a word, whitespace, number
     * or any of the following caracters -_~,;[]().
     *
     * If you don't need to handle multi-byte characters you can use preg_replace
     * rather than mb_ereg_replace.
     * 
     * @param (string) $filename - Uploaded file name.
     * @author Sean Vieira
     * @see http://stackoverflow.com/a/2021729
     */
    private static function sanitize_file_uploaded_name($filename){
        /* Remove anything which isn't a word, whitespace, number
     * or any of the following caracters -_~,;[]().
     * If you don't need to handle multi-byte characters
     * you can use preg_replace rather than mb_ereg_replace
     * Thanks @Łukasz Rysiak!
     */
        $newName = mb_ereg_replace("([^\w\s\d\-_~,;\[\]\(\).])", '', $filename);
        // Remove any runs of periods (thanks falstro!)
        $newName = mb_ereg_replace("([\.]{2,})", '', $newName);

        return $newName;
    }

    /**
     * Check $_FILES[][name] length.
     *
     * @param (string) $filename - Uploaded file name.
     * @author Yousef Ismaeil Cliprz.
     * @See http://php.net/manual/es/function.move-uploaded-file.php#111412
     */
    private function check_file_uploaded_length($filename){
        return (bool) ((mb_strlen($filename, 'UTF-8') < 250) ? true : false);
    }
    
}

?>