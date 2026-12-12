#ifndef RELASI_H
#define RELASI_H

#include "genre.h"

bool hapusRelasiDariGenre(adrGenre G, string idFilm);
int deleteRelasi(ListGenre &LG, string idGenre, string idFilm);
int deleteFilm(ListFilm &LF, ListGenre &LG, string idFilm, int &relasiTerhapus);
void showFilmBesertaGenre(ListFilm LF, ListGenre LG);
void showGenreDariFilm(ListFilm LF, ListGenre LG, string idFilm);

#endif
