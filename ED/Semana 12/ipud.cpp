// iPud
// ----
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <string>

using namespace std;


class iPud {
public:
  iPud() : tiempo_total(0) { }

  void addSong(const string &name, const string &artist, int duration) {
    if(canciones.find(name) != canciones.end()) throw domain_error("ERROR");
    SongInfo is;
    is.artista = artist;
    is.duracion = duration;
    is.en_playlist = false;
    is.en_recientes = false;
    canciones[name] = is;
  }

  void addToPlaylist(const string &name) {
    auto it = canciones.find(name);
    if (it == canciones.end()) throw domain_error("ERROR");
    if (it->second.en_playlist) return;
    playlist.push_back(name);

    it->second.playlist_it = prev(playlist.end());
    it->second.en_playlist = true;
      
    tiempo_total += it->second.duracion;
  }

  string current() const {
    if(playlist.empty()) throw domain_error("ERROR");
    return playlist.front();
  }

  void play() {
    if(playlist.empty()) return;
    string name = playlist.front();
    playlist.pop_front();
      
    auto it = canciones.find(name);
    it->second.en_playlist = false;
    tiempo_total -= it->second.duracion;
    if (it->second.en_recientes) {
        recientes.erase(it->second.recent_it);
    }
      
    recientes.push_front(name);
    it->second.recent_it = recientes.begin();
    it->second.en_recientes = true;
  }

  int totalTime() const {
    return tiempo_total;
  }

  list<string> recent(int n) const {
    list<string> resultado;
    int cont = 0;
    for (auto it = recientes.begin(); it != recientes.end() && cont < n; ++it) {
        resultado.push_back(*it);
        cont++;
    }
    return resultado;
  }

  void deleteSong(const string &song) {
    auto it = canciones.find(song);
    if (it == canciones.end()) throw domain_error("ERROR");
      
    if (it->second.en_playlist) {
        tiempo_total -= it->second.duracion;
        playlist.erase(it->second.playlist_it);
    }
      
    if (it->second.en_recientes) {
        recientes.erase(it->second.recent_it);
    }
      
    canciones.erase(it);
  }


private:
  struct SongInfo {
        string artista;
        int duracion;
        list<string>::iterator playlist_it; // Para borrar de la playlist en O(1)
        list<string>::iterator recent_it;   // Para borrar de recientes en O(1)
        bool en_playlist = false;
        bool en_recientes = false;
    };

    unordered_map<string, SongInfo> canciones; // Clave: nombre de la canción
    list<string> playlist;                     // Cola de reproducción
    list<string> recientes;                    // Historial de reproducción
    int tiempo_total = 0;
};



bool tratar_caso() {
  string comando;
  cin >> comando;
  if (cin.eof()) {
    return false;
  }

  iPud ipud;

  while (comando != "FIN") {
    try {
      if (comando == "addSong")  {
        string nombre, artista;
        int duracion;
        cin >> nombre >> artista >> duracion;
        ipud.addSong(nombre, artista, duracion);
      } else if (comando == "addToPlaylist") {
        string nombre;
        cin >> nombre;
        ipud.addToPlaylist(nombre);
      } else if (comando == "current") {
        ipud.current();
      } else if (comando == "play") {
        try {
          string cancion = ipud.current();
          ipud.play();
          cout << "Sonando " << cancion << "\n";
        } catch (exception &e) {
          cout << "No hay canciones en la lista\n";
        }
      } else if (comando == "totalTime") {
        int tiempo = ipud.totalTime();
        cout << "Tiempo total " << tiempo << "\n";
      } else if (comando == "recent") {
        int n;
        cin >> n;
        list<string> canciones = ipud.recent(n);
        if (!canciones.empty()) {
          cout << "Las " << canciones.size() << " mas recientes\n";
          for (const string &s: canciones) {
            cout << "    " << s << "\n";
          }
        } else {
          cout << "No hay canciones recientes\n";
        }
      } else if (comando == "deleteSong") {
        string nombre;
        cin >> nombre;
        ipud.deleteSong(nombre);
      }
    } catch (exception &e) {
      cout << "ERROR " << comando << "\n";
    }
    cin >> comando;
  }

  cout << "---\n";

  return true;
}

int main() {
  while (tratar_caso()) {  }

  return 0;
}
