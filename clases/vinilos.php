<?php
namespace es\ucm\fdi\abd;

use es\ucm\fdi\abd\Aplicacion as Aplicacion;

class Vinilo {
  public $id;
  public $titulo;
  public $artista;
  public $lanzamiento;
  public $genero;
  public $id_genero;
  public $descripcion;
  public $valor;

  function __construct($id, $titulo, $artista, $lanzamiento, $genero, $id_genero, $descripcion, $valor) {
    $this->id = $id;
    $this->titulo = $titulo;
    $this->artista = $artista;
    $this->lanzamiento = $lanzamiento;
    $this->genero = $genero;
    $this->id_genero = $id_genero;
    $this->descripcion = $descripcion;
    $this->valor = $valor;
  }

  function mostrarInformacion($id) {
    echo "ID: " . $this->id . "<br>";
    echo "Título: " . $this->titulo . "<br>";
    echo "Artista: " . $this->artista . "<br>";
    echo "Año de lanzamiento: " . $this->lanzamiento . "<br>";
    echo "Género: " . $this->genero . "<br>";
    echo "ID del género: " . $this->id_genero . "<br>";
    echo "Descripción: " . $this->descripcion . "<br>";
    echo "Valor: " . $this->valor . "<br>";
  }


  //$vinilo = new Vinilo(1, "The Dark Side of the Moon", "Pink Floyd", 1973, "Rock Progresivo", 1, "Octavo álbum de estudio de Pink Floyd, considerado como uno de los mejores álbumes de la historia de la música", 100.00);
  //$vinilo->mostrarInformacion();

  private static function anadir($vinilo) {
    $result = false;
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = sprintf("INSERT INTO vinilo(ID, Titulo, Artista, Lanzamiento, Genero, Id Genero, Descripción, Valor) 
                    VALUES ('%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s')"
                    , $conn->real_escape_string($vinilo->id)
                    , $conn->real_escape_string($vinilo->titulo)
                    , $conn->real_escape_string($vinilo->artista)
                    , $conn->real_escape_string($vinilo->lanzamiento)
                    , $conn->real_escape_string($vinilo->genero)
                    , $conn->real_escape_string($vinilo->id_genero)
                    , $conn->real_escape_string($vinilo->descripcion)
                    , $conn->real_escape_string($vinilo->valor));
    if ($conn->query($query)){
        $vinilo->id = $conn->insert_id;
        $result = true;
    }else{
        error_log("Error BD ({$conn->errno}): {$conn->error}");
    }
    return $result;
  }

  public static function eliminarVinilo($id){
    $result = Vinilo::eliminar($id);
  }

  private static function eliminar($id) {
    $result = false;
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = sprintf("DELETE * FROM vinilos V WHERE V.id = $id");
    if ($conn->query($query)){
        $result = true;
    }else{
        error_log("Error BD ({$conn->errno}): {$conn->error}");
    }
    return $result;
  }

  static function mostrarVinilos($id){
    $vinilo = self::buscarVinilos($id);
    return $vinilo;
  }

  static function buscarVinilos($id) {
    $conn = Aplicacion::getInstance()->getConexionBd();
    $query = "SELECT * FROM vinilos WHERE ID = '$id'";
    $vinilo = array('ID', 'Titulo', 'Artista', 'Lanzamiento', 'Genero', 'ID_Genero', 'Descripcion', 'Valor');
    $result = $conn->query($query);
    if ($result != null){
        $resultado = $result->fetch_assoc();
        $vinilo['ID'] = $id;
        $vinilo['Titulo'] = $resultado['Titulo'];
        $vinilo['Artista'] = $resultado['Artista']; 
        $vinilo['Lanzamiento'] = $resultado['Lanzamiento'];
        $vinilo['Genero'] = $resultado['Genero'];
        $vinilo['ID_Genero'] = $resultado['ID_Genero']; 
        $vinilo['Descripcion'] = $resultado['Descripcion'];
        $vinilo['Valor'] = $resultado['Valor'];
        return $vinilo;
    }else{
        error_log("Error BD ({$conn->errno}):{$conn->error}");
    }

    return $vinilo;
  }
}