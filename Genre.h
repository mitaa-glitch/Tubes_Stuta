#ifndef GENRE_H
#define GENRE_H

#include "Film.h"

struct Genre {
    string idGenre;
    string namaGenre;
    string deskripsi;
    int jumlahFilm;
    int totalDurasi;
};

typedef struct elmRelasi *adrRelasi;
struct elmRelasi {
    adrFilm film;
    adrRelasi next;
};
struct ListRelasi {
    adrRelasi first;
};

typedef struct elmGenre *adrGenre;
struct elmGenre {
    Genre info;
    ListRelasi relasi;
    adrGenre next;
};
struct ListGenre {
    adrGenre first;
};

void createListGenre(ListGenre &L);
adrGenre createElmGenre(Genre data);
adrGenre findGenre(ListGenre L, string idGenre);
bool insertLastGenre(ListGenre &L, Genre data);
adrRelasi createElmRelasi(adrFilm F);
adrRelasi findRelasi(adrGenre G, string idFilm);
int insertRelasi(ListGenre &LG, ListFilm LF, string idGenre, string idFilm);
void tampilGenre(adrGenre G);
void showAllGenre(ListGenre L);
int deleteGenre(ListGenre &LG, string idGenre, int &relasiTerhapus);
void showFilmDariGenre(ListGenre LG, string idGenre);
int editRelasi(ListGenre &LG, ListFilm LF, string idGenre, string idFilmLama, string idFilmBaru);
void showGenreBesertaFilm(ListGenre LG);
void countRelasiGenre(ListGenre LG);

#endif
