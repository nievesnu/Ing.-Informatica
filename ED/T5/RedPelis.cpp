/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/

#include "RedPelis.h"


/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
RedPelis::RedPelis(int cuota, int extra_minuto) : cuotaMensual(cuota), extraMinuto(extra_minuto)
{}

/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
void RedPelis::registra_usuario(const tUsuario& usuario, const tTarjeta& tarjeta) {
    if(usuarios.contiene(usuario)) throw EUsuarioDuplicado();
    InfoUsuario info;
    info.tarjeta = tarjeta;
    usuarios.inserta(usuario, info);
}

/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
void RedPelis::registra_pelicula(const tPelicula& pelicula,const tRegistro& registro) {
    if(peliculas.contiene(pelicula)) throw EPeliculaDuplicada();
    InfoPelicula info;
    info.registro = registro;
    peliculas.inserta(pelicula, info);
}

/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
void RedPelis::mira(const tUsuario& usuario, const tPelicula& pelicula, int minutos) {
    if(!usuarios.contiene(usuario)) throw EUsuarioNoExiste();
    if(!peliculas.contiene(pelicula)) throw EPeliculaNoExiste();

    InfoPelicula infoP = peliculas.valorPara(pelicula);
    InfoUsuario infoU = usuarios.valorPara(usuario);

    infoP.minutosTotales +=minutos;
    if(infoU.minutos_por_peli.contiene(pelicula)){
        int suma = infoU.minutos_por_peli.valorPara(pelicula);
        suma += minutos;
    }else infoU.minutos_por_peli.inserta(pelicula, minutos);

    peliculas.inserta(pelicula, infoP);
    usuarios.inserta(usuario, infoU);
}

/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
InfoFactura RedPelis::factura(const tUsuario& usuario) const {
    if(!usuarios.contiene(usuario)) throw EUsuarioNoExiste();
    InfoUsuario infoU = usuarios.valorPara(usuario);
    int minutosTotales = 0;


    auto it = infoU.minutos_por_peli.begin();
    while (it != infoU.minutos_por_peli.end()) {    
        minutosTotales += it.valor();
        it.next();
    }
    int total = cuotaMensual + minutosTotales * extraMinuto;

    return InfoFactura(usuario, infoU.tarjeta, total);
}


/*
 DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
 
*/
Lista<tPelicula> RedPelis::hits(int k) const {
    Lista<tPelicula> resul;
    Lista<int> minutos;          // minutos correspondientes
    Lista<tRegistro> registros;  // registros correspondientes

    auto it = peliculas.cbegin();
    while (it != peliculas.cend()) {
        const tPelicula &idPeli = it.clave();
        const InfoPelicula &info = it.valor();
        int mins = info.minutosTotales;
        tRegistro reg = info.registro;

        // buscar posición ordenada para insertar
        auto itp = resul.begin();
        auto itm = minutos.begin();
        auto itr = registros.begin();
        bool insertado = false;

        while (itp != resul.end()) {
            if (mins > itm.elem()) {
                resul.insertar(itp.elem());
                minutos.insertar(itm.elem());
                registros.insertar(itr.elem());
                insertado = true;
                break;
            } else if (mins == *itm && reg < *itr) {
                resul.insertar(itp, idPeli);
                minutos.insertar(itm, mins);
                registros.insertar(itr, reg);
                insertado = true;
                break;
            }
            itp = resul.next(itp);
            itm = minutos.next(itm);
            itr = registros.next(itr);
        }

        if (!insertado) {
            resul.pon_final(idPeli);
            minutos.pon_final(mins);
            registros.pon_final(reg);
        }

        it = peliculas.next(it);
    }

    // quedarte con los k primeros
    Lista<tPelicula> resultadoFinal;
    auto itFinal = resul.begin();
    int cont = 0;
    while (itFinal != resul.end() && cont < k) {
        resultadoFinal.pon_final(*itFinal);
        itFinal = resul.next(itFinal);
        cont++;
    }
    return resultadoFinal;
}

