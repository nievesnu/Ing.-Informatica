#include "ipud.h"

void IPud::addSong(const Cancion &c, const Artista &a, int d)
{
    if(songs.contiene(c)) throw ECancionYaExiste();
    SongInfo sInfo(a, d);
    songs.inserta(c, sInfo);
}

void IPud::addToPlaylist(const Cancion &c)
{
    if (!songs.contiene(c)) throw ECancionNoExiste();

    SongInfo info = songs.valorPara(c);

    if (!info.inPlaylist) {
        playlist.pon_final(c);
        info.inPlaylist = true;
        duration += info.duration;
    }
}

void IPud::deleteSong(const Cancion &c)
{   
    if (!songs.contiene(c)) return;

    SongInfo info = songs.valorPara(c);

    for (auto it = playlist.begin(); it != playlist.end(); it.next())
    {
        if (c == it.elem())
        {
            playlist.eliminar(it);
            duration -= info.duration;      
        }
    }

    for (auto it = played.begin(); it != played.end(); it.next())
    {
        if (c == it.elem())
        {
            played.eliminar(it);
        }
    }
    
    songs.borra(c);   
}

void IPud::play()
{
    if(playlist.esVacia()) return;
    
    Cancion c = playlist.primero();
    auto itCan = songs.busca(c); //it sobre dicc de canciones 

    if (itCan.valor().played)
    {
        auto it = played.begin(); //iterador sobre la lista de canciones reproducidas
        while (it.elem() != c) it.next();
        played.eliminar(it);
    }

    duration -= itCan.valor().duration;
    itCan.valor().played = true;
    itCan.valor().inPlaylist = false;
    playlist.quita_ppio();
}

Cancion IPud::current() const
{
    if(playlist.esVacia()) throw EListaVacia();
    return playlist.primero();
}

int IPud::totalTime() const // vale con tan solo return duration
{
    int total = 0;
    if(!playlist.esVacia()){
        for (auto i = playlist.cbegin(); i != playlist.cend(); i.next())
        {
            if (songs.contiene(i.elem())) total += songs.valorPara(i.elem()).duration;
        }
    }
    return total;
}

Lista<string> IPud::recent(int N) const
{
    Lista<string> resul;
    auto it = played.cend();

    if(!played.esVacia()){
        for (int i = 0; i < N && it != played.cbegin(); i++)
        {
            resul.pon_final(it.elem());
            it.prev();
        }
    }
    
    return resul;
}