<?php

namespace es\fdi\ucm\abd;

use es\fdi\ucm\abd\Aplicacion as Aplicacion;
use InvalidArgumentException;

class Cliente
{
    private $id_cliente;
    private $nombre;
    private $dirección;
    private $telefono;
    private $email;
    private $password;

    public static function login($nombre, $password)
    {
        $cliente = self::buscaCliente($nombre);
        if ($cliente && $cliente->compruebaPassword($password)) {
            return true;
        }
        return false;
    }

    public static function crea($email, $nombre, $password, $direccion, $telefono){   
        $cliente = new Cliente($email, $nombre, self::hashPassword($password), $direccion, $telefono);
        return $cliente->guarda();
    }

    public function __construct($id_cliente, $nombre, $dirección, $telefono, $email){
        $this->id_cliente = $id_cliente;
        $this->nombre = $nombre;
        $this->direccion = $direccion;
        $this->telefono = $telefono;
        $this->email = $email;
        
    }
}

public function getId() {
    return $this->id_cliente;
}
public function setId() {
    return $this = $id_cliente;
}

public function getNombre() {
    return $this->nombre;
}
public function setNombre($nombre) {
    $this->nombre = $nombre;
}

public function getPassword() {
    return $this->password;
}
public function setPassword() {
    return $this = $password;
}

public function getDireccion() {
    return $this->direccion;
}
public function setDireccion($direccion) {
    $this->direccion = $direccion;
}

public function getTelefono() {
    return $this->telefono;
}
public function setTelefono($telefono) {
    $this->telefono = $telefono;
}

public function getEmail() {
    return $this->email;
}
public function setEmail($email) {
    $this->email = $email;
}

public function compruebaPassword($password){
    return password_verify($password, $this->password);
}

private function guarda() {
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query=sprintf("INSERT INTO usuarios(ID, Nombre, Dirección, Telefono, Email) 
        VALUES('%s', '%s', '%s', '%s', '%s', '%s', '%s')"
        , $conn->real_escape_string($this->id_cliente)
        , $conn->real_escape_string($this->nombre)
        , $conn->real_escape_string($this->direccion)
        , $conn->real_escape_string($this->telefono)
        , $conn->real_escape_string($this->email));
    if ( ! $conn->query($query) ) {
        error_log("Error BD ({$conn->errno}): {$conn->error}");
        return false;
    }
    $this->id = $conn->insert_id;
    return $this;
}

public static function buscaCliente() {
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = sprintf("SELECT * FROM clientes C");
    $rs = $conn->query($query);
    $result = [];
    $i = 0;
    if ($rs) {
        foreach ($rs as $fila) {
            $result[$i] = new Cliente($fila['ID'], $fila['Nombre'],
            $fila['Dirección'], $fila['Teléfono'], $fila['Correo'], $fila['Password']]);
            $i++;
        }
        $rs->free();
    } else {
        error_log("Error BD ({$conn->errno}): {$conn->error}");
    } 
    return $result;
}

public static function buscaCliente($nombre)
{
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = sprintf("SELECT * FROM clientes C WHERE C.nombre='%s'", $conn->real_escape_string($nombre));
    $rs = $conn->query($query);
    $result = false;
    if ($rs) {
        $fila = $rs->fetch_assoc();
        if ($fila) {
            $result = new Cliente($fila['ID'], $fila['Nombre'],
            $fila['Dirección'], $fila['Teléfono'], $fila['Correo'], $fila['Password']]);
        }
        $rs->free();
    } else {
        error_log("Error BD ({$conn->errno}): {$conn->error}");
    }
    return $result;
}

public static function buscaPorId($id_cliente){
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = sprintf("SELECT * FROM clientes WHERE id=%d", $id_cliente);
    $rs = $conn->query($query);
    $result = false;
    if ($rs) {
        $fila = $rs->fetch_assoc();
        if ($fila) {
            $result = new Cliente($fila['ID'], $fila['Nombre'],
            $fila['Dirección'], $fila['Teléfono'], $fila['Correo'], $fila['Password']]);
        }
        $rs->free();
    } else {
        error_log("Error BD ({$conn->errno}): {$conn->error}");
    }
    return $result;
}

private static function hashPassword($password){
    return password_hash($password, PASSWORD_DEFAULT);
}

private static function inserta($usuario)
    {
        $result = false;
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query=sprintf("INSERT INTO usuarios(Correo, Contraseña, Nombreusuario, Código_Postal, Nombre, Dirección, FotoPerfil) VALUES 
            ('%s', '%s', '%s', '%s', '%s', '%s', '%s')"
            , $conn->real_escape_string($usuario->email)
            , $conn->real_escape_string($usuario->password)
            , $conn->real_escape_string($usuario->nombreUsuario)
            , $conn->real_escape_string($usuario->codPostal)
            , $conn->real_escape_string($usuario->nombre)
            , $conn->real_escape_string($usuario->direccion)
            , $conn->real_escape_string($usuario->imagen)
        );
        if ( $conn->query($query) ) {
            $usuario->id = $conn->insert_id;
            $result = self::insertaRoles($usuario);
        } else {
            error_log("Error BD ({$conn->errno}): {$conn->error}");
        }
        return $result;
    }
    private static function actualiza($usuario)
    {
        $result = false;
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query=sprintf("UPDATE usuarios U SET Correo = '%s', Contraseña = '%s', Nombreusuario = '%s', Código_Postal='%s', Nombre='%s', Dirección='%s', FotoPerfil='%s' WHERE U.id=%d"
            , $conn->real_escape_string($usuario->email)
            , $conn->real_escape_string($usuario->password)
            , $conn->real_escape_string($usuario->nombreUsuario)
            , $conn->real_escape_string($usuario->codPostal)
            , $conn->real_escape_string($usuario->nombre)
            , $conn->real_escape_string($usuario->direccion)
            , $conn->real_escape_string($usuario->imagen)
            , $usuario->id
        );
        if ( $conn->query($query) ) {
            $result = self::borraRoles($usuario);
            if ($result) {
                $result = self::insertaRoles($usuario);
            }
        } else {
            error_log("Error BD ({$conn->errno}): {$conn->error}");
        }
        
        return $result;
    }

    private static function borra($usuario)
    {
        return self::borraPorId($usuario->id);
    }
    
    private static function borraPorId($idUsuario)
    {
        if (!$idUsuario) {
            return false;
        } 
        /* Los roles se borran en cascada por la FK
         * $result = self::borraRoles($usuario) !== false;
         */
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query = sprintf("DELETE FROM usuarios U WHERE U.id = %d"
            , $idUsuario
        );
        if ( ! $conn->query($query) ) {
            error_log("Error BD ({$conn->errno}): {$conn->error}");
            return false;
        }
        return true;
    }

    public function compruebaPassword($password)
    {
        return password_verify($password, $this->password);
    }

    public function guarda()
    {
        return self::inserta($this);
    }
    
    public function borrate()
    {
        if ($this->id !== null) {
            return self::borra($this);
        }
        return false;
    }


?>