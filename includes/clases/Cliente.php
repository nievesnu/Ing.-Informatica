<?php

namespace proyecto_abd;

use proyecto_abd\Aplicacion as Aplicacion;
use InvalidArgumentException;

class Cliente
{
    private $id_cliente;
    private $nombre;
    private $direccion;
    private $telefono;
    private $email;
    private $password;

    public static function login($nombre, $password){
        $cliente = self::buscaClienteporNombre($nombre);
        if ($cliente && $cliente->compruebaPassword($password)) {
            return $cliente;
        }
        return false;
    }

    public static function crea($email, $nombre, $password, $direccion, $telefono){   
        $id = null;
        $cliente = new Cliente($id, $nombre, $direccion, $telefono, $email, self :: hashPassword($password));
        return $cliente->guarda_interna();
    }

    public function __construct($id_cliente, $nombre, $direccion, $telefono, $email, $password){
        $this->id_cliente = $id_cliente;
        $this->nombre = $nombre;
        $this->direccion = $direccion;
        $this->telefono = $telefono;
        $this->email = $email;
        $this->password = $password;
    }

    public function getId() {
        return $this->id_cliente;
    }
    public function setId($id_cliente) {
         $this->id_cliente = $id_cliente;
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
    public function setPassword($password) {
        $this->password = $password;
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

    private function guarda_interna() {
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query=sprintf("INSERT INTO clientes(id_cliente, Nombre, Direccion, Telefono, Email, password) 
            VALUES('%s', '%s', '%s', '%s', '%s')"
            , $conn->real_escape_string($this->nombre)
            , $conn->real_escape_string($this->direccion)
            , $conn->real_escape_string($this->telefono)
            , $conn->real_escape_string($this->email)
            , $conn->real_escape_string($this->password));
        $rs = $conn->query($query);
        if ($rs) {
            $fila = $rs->fetch_assoc();
            if ($fila) {
                $result = new Cliente($fila['id_cliente'], $fila['nombre'],
                $fila['direccion'], $fila['telefono'], $fila['email'], $fila['password']);
            }
            $rs->free();
        }else{
            error_log("Error BD ({$conn->errno}): {$conn->error}");
            file_put_contents("falloBD.txt",$query);
            return false;
        }
        $this->id_cliente = $conn->insert_id;
        return $result;
    }

    
    public function guarda()
    {
        return self::inserta($this);
    }

    public static function buscaClientes() {
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query = sprintf("SELECT * FROM clientes C");
        $rs = $conn->query($query);
        $result = [];
        $i = 0;
        if ($rs) {
            foreach ($rs as $fila) {
                $result = new Cliente($fila['id_cliente'], $fila['nombre'],
                $fila['direccion'], $fila['telefono'], $fila['email'], $fila['password']);
                $i++;
            }
            $rs->free();
        } else {
            error_log("Error BD ({$conn->errno}): {$conn->error}");
        } 
        return $result;
    }

    public static function buscaClienteporNombre($nombre)
    {
        $conn = Aplicacion::getInstance()->getConexionBd();
        $query = sprintf("SELECT * FROM clientes C WHERE C.nombre='%s'", $conn->real_escape_string($nombre));
        $rs = $conn->query($query);
        $result = false;
        if ($rs) {
            $fila = $rs->fetch_assoc();
            if ($fila) {
                $result = new Cliente($fila['id_cliente'], $fila['nombre'],
                $fila['direccion'], $fila['telefono'], $fila['email'], $fila['password']);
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
                $result = new Cliente($fila['id_cliente'], $fila['nombre'],
                $fila['direccion'], $fila['telefono'], $fila['email'], $fila['password']);
            }
            $rs->free();
        } else {
            error_log("Error BD ({$conn->errno}): {$conn->error}");
        }
        return $result;
    }

    public function compruebaPassword($password){
        return password_verify($password, $this->password);
    }

    private static function hashPassword($password){
        return password_hash($password, PASSWORD_DEFAULT);
    }

    private static function inserta($cliente)
        {
            $result = false;
            $conn = Aplicacion::getInstance()->getConexionBd();
            $query=sprintf("INSERT INTO clientes(id_cliente, Nombre, Direccion, Telefono, Email, password) 
            VALUES('%s', '%s', '%s', '%s', '%s')"
           , $conn->real_escape_string($cliente->nombre)
           , $conn->real_escape_string($cliente->direccion)
           , $conn->real_escape_string($cliente->telefono)
           , $conn->real_escape_string($cliente->email)
           , $conn->real_escape_string($cliente->password));
            if ( $conn->query($query) ) {
               $result = true;
            } else {
                error_log("Error BD ({$conn->errno}): {$conn->error}");
            }
            return $result;
        }
        private static function actualiza($cliente)
        {
            $result = false;
            $conn = Aplicacion::getInstance()->getConexionBd();
            $query=sprintf("UPDATE clientes C SET Nombre = '%s', Direccion = '%s', Telefono ='%s', Email ='%s', password = '%s' password WHERE C.id=%d"
            , $conn->real_escape_string($cliente->nombre)
            , $conn->real_escape_string($cliente->direccion)
            , $conn->real_escape_string($cliente->telefono)
            , $conn->real_escape_string($cliente->email)
            , $conn->real_escape_string($cliente->password)
            , $cliente->id
            );
            if ( $conn->query($query) ) {
                $result = true;
             } else {
                 error_log("Error BD ({$conn->errno}): {$conn->error}");
             }
             
            return $result;
        }

        private static function borra($cliente)
        {
            return self::borraPorId($cliente->id_cliente);
        }
        
        private static function borraPorId($id_cliente)
        {
            if (!$id_cliente) {
                return false;
            } 
            
            $conn = Aplicacion::getInstance()->getConexionBd();
            $query = sprintf("DELETE FROM clientes C WHERE c.id_cliente = %d", $id_cliente);
            if ( ! $conn->query($query) ) {
                error_log("Error BD ({$conn->errno}): {$conn->error}");
                return false;
            }
            return true;
        }
        
        public function borrate()
        {
            if ($this->id_cliente !== null) {
                return self::borra($this);
            }
            return false;
        }

    }
?>