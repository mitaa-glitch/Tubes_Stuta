#include "Genre.h"

void createListGenre(ListGenre &L) {
    L.first = NULL;
}

adrGenre createElmGenre(Genre data) {
    adrGenre P = new elmGenre;
    P->info = data;
    P->info.jumlahFilm = 0;
    P->info.totalDurasi = 0;
    P->relasi.first = NULL;
    P->next = NULL;
    return P;
}

adrGenre findGenre(ListGenre L, string idGenre) {
    adrGenre P = L.first;
    while (P != NULL) {
        if (P->info.idGenre == idGenre) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool insertLastGenre(ListGenre &L, Genre data) {
    if (findGenre(L, data.idGenre) != NULL) {
        return false;
    }
    adrGenre P = createElmGenre(data);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrGenre Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

adrRelasi createElmRelasi(adrFilm F) {
    adrRelasi R = new elmRelasi;
    R->film = F;
    R->next = NULL;
    return R;
}

adrRelasi findRelasi(adrGenre G, string idFilm) {
    adrRelasi R = G->relasi.first;
    while (R != NULL) {
        if (R->film->info.idFilm == idFilm) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

int insertRelasi(ListGenre &LG, ListFilm LF, string idGenre, string idFilm) {
    adrGenre G = findGenre(LG, idGenre);
    if (G == NULL) {
        return 1;
    }
    adrFilm F = findFilm(LF, idFilm);
    if (F == NULL) {
        return 2;
    }
    if (findRelasi(G, idFilm) != NULL) {
        return 3;
    }
    adrRelasi R = createElmRelasi(F);
    if (G->relasi.first == NULL) {
        G->relasi.first = R;
    } else {
        adrRelasi Q = G->relasi.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    G->info.jumlahFilm++;
    G->info.totalDurasi += F->info.durasi;
    return 0;
}

void tampilGenre(adrGenre G) {
    cout << "ID Genre     : " << G->info.idGenre << endl;
    cout << "Nama Genre   : " << G->info.namaGenre << endl;
    cout << "Deskripsi    : " << G->info.deskripsi << endl;
    cout << "Jumlah Film  : " << G->info.jumlahFilm << endl;
    cout << "Total Durasi : " << G->info.totalDurasi << " menit" << endl;
}

void showAllGenre(ListGenre L) {
    if (L.first == NULL) {
        cout << "List Genre masih kosong." << endl;
        return;
    }
    cout << left << setw(8) << "ID" << setw(14) << "Nama" << setw(34) << "Deskripsi"
         << setw(14) << "Jumlah Film" << "Total Durasi" << endl;
    cout << string(80, '-') << endl;
    adrGenre P = L.first;
    while (P != NULL) {
        cout << left << setw(8) << P->info.idGenre << setw(14) << P->info.namaGenre
             << setw(34) << P->info.deskripsi << setw(14) << P->info.jumlahFilm
             << P->info.totalDurasi << " menit" << endl;
        P = P->next;
    }
}

int deleteGenre(ListGenre &LG, string idGenre, int &relasiTerhapus) {
    relasiTerhapus = 0;
    adrGenre prec = NULL;
    adrGenre G = LG.first;
    while (G != NULL && G->info.idGenre != idGenre) {
        prec = G;
        G = G->next;
    }
    if (G == NULL) {
        return 1;
    }

    while (G->relasi.first != NULL) {
        adrRelasi R = G->relasi.first;
        G->relasi.first = R->next;
        delete R;
        relasiTerhapus++;
    }

    if (prec == NULL) {
        LG.first = G->next;
    } else {
        prec->next = G->next;
    }
    delete G;
    return 0;
}

void showFilmDariGenre(ListGenre LG, string idGenre) {
    adrGenre G = findGenre(LG, idGenre);
    if (G == NULL) {
        cout << "Genre dengan ID " << idGenre << " tidak ditemukan." << endl;
        return;
    }
    cout << "Genre : " << G->info.namaGenre << " (" << G->info.idGenre << ")" << endl;
    if (G->relasi.first == NULL) {
        cout << "Genre ini belum memiliki film." << endl;
        return;
    }
    adrRelasi R = G->relasi.first;
    while (R != NULL) {
        cout << endl;
        tampilFilm(R->film);
        R = R->next;
    }
}


int editRelasi(ListGenre &LG, ListFilm LF, string idGenre, string idFilmLama, string idFilmBaru) {
    adrGenre G = findGenre(LG, idGenre);
    if (G == NULL) {
        return 1;
    }
    adrRelasi R = findRelasi(G, idFilmLama);
    if (R == NULL) {
        return 2;
    }
    adrFilm F = findFilm(LF, idFilmBaru);
    if (F == NULL) {
        return 3;
    }
    if (findRelasi(G, idFilmBaru) != NULL) {
        return 4;
    }
    G->info.totalDurasi = G->info.totalDurasi - R->film->info.durasi + F->info.durasi;
    R->film = F;
    return 0;
}

void showGenreBesertaFilm(ListGenre LG) {
    if (LG.first == NULL) {
        cout << "List Genre masih kosong." << endl;
        return;
    }
    adrGenre G = LG.first;
    while (G != NULL) {
        tampilGenre(G);
        if (G->relasi.first == NULL) {
            cout << "Film         : belum ada film" << endl;
        } else {
            cout << "Daftar Film  :" << endl;
            adrRelasi R = G->relasi.first;
            int no = 1;
            while (R != NULL) {
                cout << "  " << no << ". " << R->film->info.idFilm
                     << " | " << R->film->info.judul
                     << " | " << R->film->info.sutradara
                     << " | " << R->film->info.durasi << " menit"
                     << " | " << R->film->info.tahunRilis
                     << " | rating " << R->film->info.rating << endl;
                R = R->next;
                no++;
            }
        }
        cout << string(60, '-') << endl;
        G = G->next;
    }
}

void countRelasiGenre(ListGenre LG) {
    if (LG.first == NULL) {
        cout << "List Genre masih kosong." << endl;
        return;
    }
    cout << left << setw(8) << "ID" << setw(14) << "Nama" << "Jumlah Relasi" << endl;
    cout << string(40, '-') << endl;
    adrGenre G = LG.first;
    while (G != NULL) {
        int jumlah = 0;
        adrRelasi R = G->relasi.first;
        while (R != NULL) {
            jumlah++;
            R = R->next;
        }
        cout << left << setw(8) << G->info.idGenre << setw(14) << G->info.namaGenre << jumlah << endl;
        G = G->next;
    }
}
