#include "film.h"

void createListFilm(ListFilm &L) {
    L.first = NULL;
}

adrFilm createElmFilm(Film data) {
    adrFilm P = new elmFilm;
    P->info = data;
    P->next = NULL;
    return P;
}

adrFilm findFilm(ListFilm L, string idFilm) {
    adrFilm P = L.first;
    while (P != NULL) {
        if (P->info.idFilm == idFilm) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool insertLastFilm(ListFilm &L, Film data) {
    if (findFilm(L, data.idFilm) != NULL) {
        return false;
    }
    adrFilm P = createElmFilm(data);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrFilm Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

void tampilFilm(adrFilm P) {
    cout << "ID Film      : " << P->info.idFilm << endl;
    cout << "Judul        : " << P->info.judul << endl;
    cout << "Sutradara    : " << P->info.sutradara << endl;
    cout << "Durasi       : " << P->info.durasi << " menit" << endl;
    cout << "Tahun Rilis  : " << P->info.tahunRilis << endl;
    cout << "Rating       : " << fixed << setprecision(1) << P->info.rating << endl;
}

void showAllFilm(ListFilm L) {
    if (L.first == NULL) {
        cout << "List Film masih kosong." << endl;
        return;
    }
    cout << left << setw(8) << "ID" << setw(26) << "Judul" << setw(22) << "Sutradara"
         << setw(10) << "Durasi" << setw(8) << "Tahun" << "Rating" << endl;
    cout << string(80, '-') << endl;
    adrFilm P = L.first;
    while (P != NULL) {
        cout << left << setw(8) << P->info.idFilm << setw(26) << P->info.judul
             << setw(22) << P->info.sutradara << setw(10) << P->info.durasi
             << setw(8) << P->info.tahunRilis << fixed << setprecision(1) << P->info.rating << endl;
        P = P->next;
    }
}
