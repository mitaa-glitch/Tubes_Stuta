#include "film.h"
#include "genre.h"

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

int main() {
    ListFilm LF;
    ListGenre LG;
    createListFilm(LF);
    createListGenre(LG);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << endl;
        cout << "===== SISTEM PENGELOLAAN DATA FILM DAN GENRE BIOSKOP =====" << endl;
        cout << "11. Insert data film" << endl;
        cout << "14. Find data film" << endl;
        cout << "15. Show all data di List Film" << endl;
        cout << "0.  Keluar" << endl;
        cout << "Pilihan menu : ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
        }
        cout << endl;

        switch (pilihan) {
            case 11: menuInsertFilm(LF); break;
            case 14: menuFindFilm(LF); break;
            case 15: menuShowAllFilm(LF); break;
            case 0: cout << "Program selesai." << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    }
    return 0;
}
