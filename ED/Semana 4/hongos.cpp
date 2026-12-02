// Experimento con hongos
// -----------------------
// Estructuras de datos

/*
  En este ejercicio solamente pueden utilizarse las colecciones vistas durante
  esta semana: pilas, colas, o dobles colas.

  En lugar de utilizar las implementaciones vistas en clase, utilizad las que
  vienen implementadas en la biblioteca estándar de C++, que son las
  siguientes:

  - queue, definida en el fichero de cabecera <queue>
    Documentación: https://en.cppreference.com/w/cpp/container/queue

  - stack, definida en el fichero de cabecera <stack>
    Documentación: https://en.cppreference.com/w/cpp/container/stack

  - deque, definida en el fichero de cabecera <deque>
    Documentación: https://en.cppreference.com/w/cpp/container/deque

  Añade los #include con los ficheros de cabecera del TAD o los TADs que
  vais a utilizar.
*/

#include <iostream>
#include <cassert>
#include <string>
#include <stack>
#include <deque>
#include <queue>

using namespace std;

// Implementa aquí la función para tratar UN caso de prueba. La función
// devuelve false si, en lugar de encontrarse con un caso de prueba, se ha
// topado con la marca de fin de fichero. Por el contrario, si se ha
// encontrado con un caso de prueba y lo ha procesado, devuelve true.

// No olvides indicar y justificar el coste de la función.

bool tratar_caso()
{
  int N, M, T;

  if (!(cin >> N >> M >> T))
  {
    return false;
  }

  queue<int> q_adultos;
  queue<int> q_yemas;

  for (int i = 0; i < N - 1; i++)
  {
    q_adultos.push(0);
  }
  q_adultos.push(1); //el hongo inicial

  int crecimiento = M - N;
  for (int i = 0; i < crecimiento; i++)
  {
    q_yemas.push(0); 
  }

  for (int i = 0; i < T; i++)
  {
    int listos_para_reproducirse = q_adultos.front();
    q_adultos.pop();

    int nuevas_yemas_maduras = q_yemas.front();
    q_yemas.pop();

    q_adultos.push(nuevas_yemas_maduras + listos_para_reproducirse);

    q_yemas.push(listos_para_reproducirse);
  }

  int total_hongos = 0;

  while (!q_adultos.empty())
  {
    total_hongos += q_adultos.front();
    q_adultos.pop();
  }

  while (!q_yemas.empty())
  {
    total_hongos += q_yemas.front();
    q_yemas.pop();
  }

  cout << total_hongos << "\n";
  return true;
}

int main()
{
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso())
  {
  }

  return 0;
}
