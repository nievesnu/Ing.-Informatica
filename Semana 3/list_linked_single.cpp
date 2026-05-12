#include <iostream>
#include "list_linked_single.h"

int contar_caracteres(const ListLinkedSingle<std::string> &l) {
  int suma = 0;
  for (int i = 0; i < l.size(); i++) {
    suma += l.at(i).length();
  }
  return suma;
}

int contar_caracteres(const ListLinkedSingle<std::string> &l) {
  int suma = 0;
  for (int i = 0; i < l.size(); i++) {
    suma += l[i].length();
  }
  return suma;
}

int main() {
  ListLinkedSingle<std::string> l;
  l.push_back("David");
  l.push_back("Maria");
  l.push_back("Elvira");

  std::string &m = l.at(1);
  m = "Manuel";
  l.display(); std::cout << std::endl;

  std::cout << contar_caracteres(l) << std::endl;
  ListLinkedSingle<std::string> l1;
  l1.push_back("David");
  l1.push_back("Maria");
  l1.push_back("Elvira");

  ListLinkedSingle l2 = l1;

  // La siguiente inserción debería afectar solamente a l2
  l2.push_back("Daniel");

  // Comprobamos que l1 sigue intacto
  l1.display();
  std::cout << std::endl;
  l2.display();
  std::cout << std::endl;
  ListLinkedSingle<std::string> l3;
  l3.push_back("David");
  l3.push_back("Maria");
  l3.push_back("Elvira");

  std::string &m = l3.at(1);
  m = "Manuel";
  l3.display();
  std::cout << std::endl;

  std::cout << contar_caracteres(l3) << std::endl;
  
  ListLinkedSingle<std::string> l4;
  l4.push_back("David");
  l4.push_back("Maria");
  l4.push_back("Elvira");

  std::string &m = l4[1];
  m = "Manuel";
  std::cout << l4 << std::endl;

  std::cout << contar_caracteres(l4) << std::endl;

  ListLinkedSingle<std::string> l5;
  l5.push_back("David");
  l5.push_back("Maria");
  l5.push_back("Elvira");

  std::string &m = l5[1];
  m = "Manuel";
  std::cout << l5 << std::endl;

  std::cout << contar_caracteres(l5) << std::endl;

  ListLinkedSingle<std::string> l6;
  l6.push_back("David");
  l6.push_back("Maria");
  l6.push_back("Elvira");

  std::string &m = l6[1];
  m = "Manuel";
  std::cout << l6 << std::endl;

  std::cout << contar_caracteres(l6) << std::endl;
  /*
  l.display(); std::cout << std::endl;
  
  std::cout << "Elemento 1: " << l.at(1) << std::endl;

  l.pop_front();
  l.display(); std::cout << std::endl;
  
  return 0;
  */

}