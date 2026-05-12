
#include <iostream>
#include <iomanip>
#include <cassert>

using Duracion = int;

class Hora {
public:
  Hora(int horas, int minutos, int segundos)
    : num_segundos(horas * 3600 + minutos * 60 + segundos) {
    assert (0 <= horas && horas < 24);
    assert (0 <= minutos && minutos < 60);
    assert (0 <= segundos && segundos < 60);
  }

  int horas() const { return num_segundos / 3600; }
  int minutos() const { return (num_segundos % 3600) / 60; }
  int segundos() const { return (num_segundos % 60); }

  Hora sumar_duracion(Duracion segundos) const { 
    Hora result(0, 0, 0);
    result.num_segundos = (num_segundos + segundos) % (24 * 3600);
    return result;
  }

  Duracion diferencia(const Hora &otra) const {
    return num_segundos - otra.num_segundos;
  }

private:
  int num_segundos;
};



std::ostream & operator<<(std::ostream & out, const Hora &h) {
  out << std::setfill('0')
      << std::setw(2) << h.horas() << ":"
      << std::setw(2) << h.minutos() << ":"
      << std::setw(2) << h.segundos();
  return out;
}

using namespace std;


Hora hora_pastilla(const Hora &primera, const Hora &ultima, int num_pastillas, int n) {
  int num_segundos_dif = ultima.diferencia(primera);
  // Si la hora de la ultima es menor que la primera, nos quedara
  // un numero negativo. Entonces num_segundos_dif debe ser
  // primera.diferencia(ultima), o equivalentemente sumar el numero de
  // segundos de un dia.
  
  assert(num_pastillas >= 2);
  assert(1 <= n && n <= num_pastillas);

  int diff = ultima.diferencia(primera);

  if (diff < 0) {
    diff += 24 * 3600;
  }

  double intervalo = static_cast<double>(diff) / (num_pastillas - 1);

  int segundos_desde_primera =
      static_cast<int>(intervalo * (n - 1) + 0.5); // redondeo correcto

  return primera.sumar_duracion(segundos_desde_primera);
}


int main() {
  Hora primera(23, 00, 00), ultima(2, 0, 30);
  for (int i = 1; i <= 3; i++) {
    cout << hora_pastilla(primera, ultima, 3, i) << endl;
  }

  return 0;
}
