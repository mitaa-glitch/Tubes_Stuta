#ifndef FILM_H
#define FILM_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Film {
    string idFilm;
    string judul;
    string sutradara;
    int durasi;
    int tahunRilis;
    float rating;
};

typedef struct elmFilm *adrFilm;
struct elmFilm {
    Film info;
    adrFilm next;
};
struct ListFilm {
    adrFilm first;
};

void createListFilm(ListFilm &L);
adrFilm createElmFilm(Film data);
adrFilm findFilm(ListFilm L, string idFilm);
bool insertLastFilm(ListFilm &L, Film data);
void tampilFilm(adrFilm P);
void showAllFilm(ListFilm L);

#endif
