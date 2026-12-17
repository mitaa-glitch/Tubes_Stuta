#include "Film.h"
#include "Genre.h"
#include "Relasi.h"

Film inputFilm() {
    Film f;
    cout << "ID Film (contoh FL01)  : ";
    cin >> f.idFilm;
    cout << "Judul                  : ";
    cin >> ws;
    getline(cin, f.judul);
    cout << "Sutradara              : ";
    getline(cin, f.sutradara);
    do {
        cout << "Durasi (menit)         : ";
        cin >> f.durasi;
        if (f.durasi <= 0) {
            cout << "Durasi harus lebih dari 0." << endl;
        }
    } while (f.durasi <= 0);
    cout << "Tahun Rilis            : ";
    cin >> f.tahunRilis;
    do {
        cout << "Rating (0 sampai 10)   : ";
        cin >> f.rating;
        if (f.rating < 0 || f.rating > 10) {
            cout << "Rating harus 0 sampai 10." << endl;
        }
    } while (f.rating < 0 || f.rating > 10);
    return f;
}

void menuInsertFilm(ListFilm &LF) {
    cout << "=== Insert Data Film ===" << endl;
    Film f = inputFilm();
    if (insertLastFilm(LF, f)) {
        cout << "Film berhasil ditambahkan." << endl;
    } else {
        cout << "Gagal, ID film " << f.idFilm << " sudah digunakan." << endl;
    }
}

void menuFindFilm(ListFilm LF) {
    cout << "=== Find Data Film ===" << endl;
    string id;
    cout << "ID Film yang dicari    : ";
    cin >> id;
    adrFilm P = findFilm(LF, id);
    if (P != NULL) {
        cout << "Film ditemukan." << endl;
        tampilFilm(P);
    } else {
        cout << "Film dengan ID " << id << " tidak ditemukan." << endl;
    }
}

void menuShowAllFilm(ListFilm LF) {
    cout << "=== Show All Data di List Film ===" << endl;
    showAllFilm(LF);
}

Genre inputGenre() {
    Genre g;
    cout << "ID Genre (contoh GN01) : ";
    cin >> g.idGenre;
    cout << "Nama Genre             : ";
    cin >> ws;
    getline(cin, g.namaGenre);
    cout << "Deskripsi              : ";
    getline(cin, g.deskripsi);
    g.jumlahFilm = 0;
    g.totalDurasi = 0;
    return g;
}

void menuInsertGenre(ListGenre &LG) {
    cout << "=== Insert Data Genre ===" << endl;
    Genre g = inputGenre();
    if (insertLastGenre(LG, g)) {
        cout << "Genre berhasil ditambahkan." << endl;
    } else {
        cout << "Gagal, ID genre " << g.idGenre << " sudah digunakan." << endl;
    }
}

void menuInsertRelasi(ListGenre &LG, ListFilm LF) {
    cout << "=== Insert Relasi ===" << endl;
    if (LG.first == NULL || LF.first == NULL) {
        cout << "List Genre dan List Film harus berisi data terlebih dahulu." << endl;
        return;
    }
    showAllGenre(LG);
    cout << endl;
    showAllFilm(LF);
    cout << endl;
    string idGenre, idFilm;
    cout << "ID Genre : ";
    cin >> idGenre;
    cout << "ID Film  : ";
    cin >> idFilm;
    int hasil = insertRelasi(LG, LF, idGenre, idFilm);
    if (hasil == 0) {
        cout << "Relasi berhasil ditambahkan." << endl;
    } else if (hasil == 1) {
        cout << "Gagal, genre dengan ID " << idGenre << " tidak ditemukan." << endl;
    } else if (hasil == 2) {
        cout << "Gagal, film dengan ID " << idFilm << " tidak ditemukan." << endl;
    } else {
        cout << "Gagal, relasi genre " << idGenre << " dan film " << idFilm << " sudah ada." << endl;
    }
}

void menuFindGenre(ListGenre LG) {
    cout << "=== Find Data Genre ===" << endl;
    string id;
    cout << "ID Genre yang dicari   : ";
    cin >> id;
    adrGenre G = findGenre(LG, id);
    if (G != NULL) {
        cout << "Genre ditemukan." << endl;
        tampilGenre(G);
    } else {
        cout << "Genre dengan ID " << id << " tidak ditemukan." << endl;
    }
}

void menuFindRelasi(ListGenre LG) {
    cout << "=== Find Relasi ===" << endl;
    string idGenre, idFilm;
    cout << "ID Genre : ";
    cin >> idGenre;
    cout << "ID Film  : ";
    cin >> idFilm;
    adrGenre G = findGenre(LG, idGenre);
    if (G == NULL) {
        cout << "Genre dengan ID " << idGenre << " tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = findRelasi(G, idFilm);
    if (R != NULL) {
        cout << "Relasi ditemukan." << endl;
        cout << "Genre : " << G->info.namaGenre << " (" << G->info.idGenre << ")" << endl;
        cout << "Film  : " << R->film->info.judul << " (" << R->film->info.idFilm << ")" << endl;
    } else {
        cout << "Genre " << G->info.namaGenre << " belum berelasi dengan film " << idFilm << "." << endl;
    }
}

void menuShowAllGenre(ListGenre LG) {
    cout << "=== Show All Data di List Genre ===" << endl;
    showAllGenre(LG);
}

void menuDeleteFilm(ListFilm &LF, ListGenre &LG) {
    cout << "=== Delete Data Film ===" << endl;
    string id;
    cout << "ID Film yang dihapus   : ";
    cin >> id;
    int relasiTerhapus;
    if (deleteFilm(LF, LG, id, relasiTerhapus) == 0) {
        cout << "Film " << id << " berhasil dihapus beserta " << relasiTerhapus << " relasinya." << endl;
    } else {
        cout << "Film dengan ID " << id << " tidak ditemukan." << endl;
    }
}

void menuDeleteRelasi(ListGenre &LG) {
    cout << "=== Delete Relasi ===" << endl;
    string idGenre, idFilm;
    cout << "ID Genre : ";
    cin >> idGenre;
    cout << "ID Film  : ";
    cin >> idFilm;
    int hasil = deleteRelasi(LG, idGenre, idFilm);
    if (hasil == 0) {
        cout << "Relasi berhasil dihapus. Genre dan film tetap ada." << endl;
    } else if (hasil == 1) {
        cout << "Genre dengan ID " << idGenre << " tidak ditemukan." << endl;
    } else {
        cout << "Relasi genre " << idGenre << " dan film " << idFilm << " tidak ditemukan." << endl;
    }
}

void menuShowFilmBesertaGenre(ListFilm LF, ListGenre LG) {
    cout << "=== Show Data Film beserta Genre ===" << endl;
    showFilmBesertaGenre(LF, LG);
}

void menuShowGenreDariFilm(ListFilm LF, ListGenre LG) {
    cout << "=== Show Data Genre dari Film Tertentu ===" << endl;
    string id;
    cout << "ID Film : ";
    cin >> id;
    showGenreDariFilm(LF, LG, id);
}

void menuCountRelasiFilm(ListFilm LF, ListGenre LG) {
    cout << "=== Count Relasi Film Tertentu ===" << endl;
    string id;
    cout << "ID Film : ";
    cin >> id;
    adrFilm F = findFilm(LF, id);
    if (F == NULL) {
        cout << "Film dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    cout << "Film " << F->info.judul << " memiliki " << countRelasiFilm(LG, id) << " relasi genre." << endl;
}

void menuCountFilmTanpaRelasi(ListFilm LF, ListGenre LG) {
    cout << "=== Count Film Tanpa Relasi ===" << endl;
    int jumlah = countFilmTanpaRelasi(LF, LG);
    cout << "Jumlah film tanpa relasi : " << jumlah << endl;
}

void menuShowGenreBesertaFilm(ListGenre LG) {
    cout << "=== Show Data Genre beserta Film ===" << endl;
    showGenreBesertaFilm(LG);
}

void menuCountRelasiGenre(ListGenre LG) {
    cout << "=== Count Relasi Setiap Genre ===" << endl;
    countRelasiGenre(LG);
}

void menuDeleteGenre(ListGenre &LG) {
    cout << "=== Delete Data Genre ===" << endl;
    string id;
    cout << "ID Genre yang dihapus  : ";
    cin >> id;
    int relasiTerhapus;
    if (deleteGenre(LG, id, relasiTerhapus) == 0) {
        cout << "Genre " << id << " berhasil dihapus beserta " << relasiTerhapus << " relasinya." << endl;
    } else {
        cout << "Genre dengan ID " << id << " tidak ditemukan." << endl;
    }
}

void menuShowFilmDariGenre(ListGenre LG) {
    cout << "=== Show Data Film dari Genre Tertentu ===" << endl;
    string id;
    cout << "ID Genre : ";
    cin >> id;
    showFilmDariGenre(LG, id);
}

void menuEditRelasi(ListGenre &LG, ListFilm LF) {
    cout << "=== Edit Relasi ===" << endl;
    string idGenre, idFilmLama, idFilmBaru;
    cout << "ID Genre     : ";
    cin >> idGenre;
    cout << "ID Film lama : ";
    cin >> idFilmLama;
    cout << "ID Film baru : ";
    cin >> idFilmBaru;
    int hasil = editRelasi(LG, LF, idGenre, idFilmLama, idFilmBaru);
    if (hasil == 0) {
        cout << "Relasi berhasil diubah." << endl;
    } else if (hasil == 1) {
        cout << "Genre dengan ID " << idGenre << " tidak ditemukan." << endl;
    } else if (hasil == 2) {
        cout << "Genre " << idGenre << " tidak berelasi dengan film " << idFilmLama << "." << endl;
    } else if (hasil == 3) {
        cout << "Film dengan ID " << idFilmBaru << " tidak ditemukan." << endl;
    } else {
        cout << "Gagal, film " << idFilmBaru << " sudah berelasi dengan genre " << idGenre << "." << endl;
    }
}

void isiDataContoh(ListFilm &LF, ListGenre &LG) {
    insertLastGenre(LG, {"GN01", "Aksi", "Film penuh adegan laga", 0, 0});
    insertLastGenre(LG, {"GN02", "Komedi", "Film yang mengundang tawa", 0, 0});
    insertLastGenre(LG, {"GN03", "Horor", "Film bernuansa menyeramkan", 0, 0});
    insertLastGenre(LG, {"GN04", "Romantis", "Film bertema percintaan", 0, 0});
    insertLastFilm(LF, {"FL01", "The Raid", "Gareth Evans", 101, 2011, 7.6f});
    insertLastFilm(LF, {"FL02", "Agak Laen", "Muhadkly Acho", 119, 2024, 8.0f});
    insertLastFilm(LF, {"FL03", "Pengabdi Setan", "Joko Anwar", 107, 2017, 6.5f});
    insertLastFilm(LF, {"FL04", "Dilan 1990", "Fajar Bustomi", 110, 2018, 6.7f});
    insertLastFilm(LF, {"FL05", "Laskar Pelangi", "Riri Riza", 124, 2008, 7.7f});
    insertRelasi(LG, LF, "GN01", "FL01");
    insertRelasi(LG, LF, "GN02", "FL02");
    insertRelasi(LG, LF, "GN03", "FL02");
    insertRelasi(LG, LF, "GN03", "FL03");
    insertRelasi(LG, LF, "GN04", "FL04");
    cout << "Data contoh berhasil dimuat." << endl;
}

int main() {
    ListFilm LF;
    ListGenre LG;
    createListFilm(LF);
    createListGenre(LG);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << endl;
        cout << "===== SISTEM PENGELOLAAN DATA FILM DAN GENRE BIOSKOP =====" << endl;
        cout << "1.  Insert data genre" << endl;
        cout << "2.  Insert relasi" << endl;
        cout << "3.  Delete data genre" << endl;
        cout << "4.  Find data genre" << endl;
        cout << "5.  Find relasi" << endl;
        cout << "6.  Show all data di List Genre" << endl;
        cout << "7.  Show data film dari genre tertentu" << endl;
        cout << "8.  Show data genre beserta data film" << endl;
        cout << "9.  Count relasi setiap genre" << endl;
        cout << "10. Edit relasi" << endl;
        cout << "11. Insert data film" << endl;
        cout << "12. Delete data film" << endl;
        cout << "13. Delete relasi" << endl;
        cout << "14. Find data film" << endl;
        cout << "15. Show all data di List Film" << endl;
        cout << "16. Show data film beserta data genre" << endl;
        cout << "17. Show data genre dari film tertentu" << endl;
        cout << "18. Count relasi film tertentu" << endl;
        cout << "19. Count film tanpa relasi" << endl;
        cout << "99. Muat data contoh" << endl;
        cout << "0.  Keluar" << endl;
        cout << "Pilihan menu : ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
        }
        cout << endl;

        switch (pilihan) {
            case 1: menuInsertGenre(LG); break;
            case 2: menuInsertRelasi(LG, LF); break;
            case 3: menuDeleteGenre(LG); break;
            case 4: menuFindGenre(LG); break;
            case 5: menuFindRelasi(LG); break;
            case 6: menuShowAllGenre(LG); break;
            case 7: menuShowFilmDariGenre(LG); break;
            case 8: menuShowGenreBesertaFilm(LG); break;
            case 9: menuCountRelasiGenre(LG); break;
            case 10: menuEditRelasi(LG, LF); break;
            case 11: menuInsertFilm(LF); break;
            case 12: menuDeleteFilm(LF, LG); break;
            case 13: menuDeleteRelasi(LG); break;
            case 14: menuFindFilm(LF); break;
            case 15: menuShowAllFilm(LF); break;
            case 16: menuShowFilmBesertaGenre(LF, LG); break;
            case 17: menuShowGenreDariFilm(LF, LG); break;
            case 18: menuCountRelasiFilm(LF, LG); break;
            case 19: menuCountFilmTanpaRelasi(LF, LG); break;
            case 99: isiDataContoh(LF, LG); break;
            case 0: cout << "Program selesai." << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    }
    return 0;
}
