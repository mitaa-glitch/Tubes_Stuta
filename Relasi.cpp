#include "Relasi.h"

bool hapusRelasiDariGenre(adrGenre G, string idFilm) {
    adrRelasi R = G->relasi.first;
    adrRelasi prev = NULL;
    while (R != NULL && R->film->info.idFilm != idFilm) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;
    }
    if (prev == NULL) {
        G->relasi.first = R->next;
    } else {
        prev->next = R->next;
    }
    G->info.jumlahFilm--;
    G->info.totalDurasi -= R->film->info.durasi;
    delete R;
    return true;
}

int deleteRelasi(ListGenre &LG, string idGenre, string idFilm) {
    adrGenre G = findGenre(LG, idGenre);
    if (G == NULL) {
        return 1;
    }
    if (!hapusRelasiDariGenre(G, idFilm)) {
        return 2;
    }
    return 0;
}

int deleteFilm(ListFilm &LF, ListGenre &LG, string idFilm, int &relasiTerhapus) {
    relasiTerhapus = 0;
    adrFilm P = LF.first;
    adrFilm prev = NULL;
    while (P != NULL && P->info.idFilm != idFilm) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return 1;
    }
    adrGenre G = LG.first;
    while (G != NULL) {
        if (hapusRelasiDariGenre(G, idFilm)) {
            relasiTerhapus++;
        }
        G = G->next;
    }
    if (prev == NULL) {
        LF.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return 0;
}

void showFilmBesertaGenre(ListFilm LF, ListGenre LG) {
    if (LF.first == NULL) {
        cout << "List Film masih kosong." << endl;
        return;
    }
    adrFilm P = LF.first;
    while (P != NULL) {
        cout << P->info.idFilm << " | " << P->info.judul << " (" << P->info.durasi << " menit)" << endl;
        cout << "     Genre : ";
        bool ada = false;
        adrGenre G = LG.first;
        while (G != NULL) {
            if (findRelasi(G, P->info.idFilm) != NULL) {
                if (ada) {
                    cout << ", ";
                }
                cout << G->info.namaGenre;
                ada = true;
            }
            G = G->next;
        }
        if (!ada) {
            cout << "belum memiliki genre";
        }
        cout << endl;
        P = P->next;
    }
}

void showGenreDariFilm(ListFilm LF, ListGenre LG, string idFilm) {
    adrFilm F = findFilm(LF, idFilm);
    if (F == NULL) {
        cout << "Film dengan ID " << idFilm << " tidak ditemukan." << endl;
        return;
    }
    cout << "Film : " << F->info.judul << " (" << F->info.idFilm << ")" << endl;
    int jumlah = 0;
    adrGenre G = LG.first;
    while (G != NULL) {
        if (findRelasi(G, idFilm) != NULL) {
            jumlah++;
            cout << jumlah << ". " << G->info.idGenre << " | " << G->info.namaGenre << endl;
        }
        G = G->next;
    }
    if (jumlah == 0) {
        cout << "Film ini belum berelasi dengan genre mana pun." << endl;
    }
}

int countRelasiFilm(ListGenre LG, string idFilm) {
    int jumlah = 0;
    adrGenre G = LG.first;
    while (G != NULL) {
        if (findRelasi(G, idFilm) != NULL) {
            jumlah++;
        }
        G = G->next;
    }
    return jumlah;
}

int countFilmTanpaRelasi(ListFilm LF, ListGenre LG) {
    int jumlah = 0;
    adrFilm P = LF.first;
    while (P != NULL) {
        if (countRelasiFilm(LG, P->info.idFilm) == 0) {
            jumlah++;
            cout << jumlah << ". " << P->info.idFilm << " | " << P->info.judul << endl;
        }
        P = P->next;
    }
    return jumlah;
}
