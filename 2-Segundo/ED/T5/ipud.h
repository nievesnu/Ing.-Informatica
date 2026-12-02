#ifndef _ipud_H
#define _ipud_H

#include <iostream>
#include <string>
#include "lista.h"
#include <string>
#include "diccionario.h"
#include "DiccionarioHash.h"

using namespace std;

class ECancionYaExiste {};
class ECancionNoExiste {};
class EListaVacia {};

using Cancion = string;
using Artista = string;

class SongInfo {
public:
    Artista artist;
    int duration;
    bool inPlaylist; //indica si esta en la lista de reproduccion
    bool played; //indica si esta en la lista de reproducidas

    SongInfo(): duration(0), inPlaylist(false), played (false) {}
    SongInfo(const Artista& a, int d) : artist(a), duration(d), inPlaylist(false), played(false) {}

};

class IPud{
 public:
 //... las operaciones pedidas...
    IPud create();
    void addSong(const Cancion& c, const Artista& a, int d);
    void addToPlaylist(const Cancion& c);
    void deleteSong(const Cancion& c);
    void play();
    Cancion current() const;
    int totalTime() const;
    Lista<Cancion> recent(int N) const;

 private:
    DiccionarioHash<Cancion, SongInfo> songs;
    Lista<string> playlist; //la lista de reproduccion, sin repeticiones
    Lista<string> played; //las ya reproducidas, sin repeticiones
    int duration; // duración de la lista de reproducción
};

#endif