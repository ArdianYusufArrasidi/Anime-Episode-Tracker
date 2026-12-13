#include "TUBES1.h"

void createList(ParentList &l) {
    l.first = nullptr;
}

adrAnime createParent(string judul, string genre, int totalEpisode) {
    adrAnime p = new ElmAnime;
    p->info.judul = judul;
    p->info.genre = genre;
    p->info.totalEpisode = totalEpisode;
    p->next = nullptr;
    p->firstChild = nullptr;
    return p;
}

adrEpisode createChild(int nomor, string judulEp, float rating, bool status) {
    adrEpisode c = new ElmEpisode;
    c->info.nomorEpisode = nomor;
    c->info.judulEpisode = judulEp;
    c->info.rating = rating;
    c->info.statusDitonton = status;
    c->next = nullptr;
    return c;
}

string ubahKeHurufKecil(string s) {
    string hasil = "";
    int i;
    for (i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            hasil = hasil + (char)(s[i] + 32);
        } else {
            hasil = hasil + s[i];
        }
    }
    return hasil;
}

adrAnime findParent(ParentList l, string judul) {
    string targetKecil = ubahKeHurufKecil(judul);
    adrAnime p = l.first;
    while (p != nullptr) {
        if (ubahKeHurufKecil(p->info.judul) == targetKecil) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void insertParent(ParentList &l, adrAnime p) {
    if (p->info.totalEpisode < 1) {
        cout << "[GAGAL] Total episode harus lebih dari 0.\n";
        p = nullptr;
        return;
    }
    if (findParent(l, p->info.judul) != nullptr) {
        cout << "[GAGAL] Anime '" << p->info.judul << "' sudah ada dalam daftar.\n";
        p = nullptr;
        return;
    }
    if (l.first == nullptr) {
        l.first = p;
    } else {
        adrAnime q = l.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
    cout << "[SUKSES] Anime '" << p->info.judul << "' berhasil ditambahkan.\n";
}

void deleteAllChild(adrAnime p) {
    adrEpisode c = p->firstChild;
    adrEpisode temp;
    while (c != nullptr) {
        temp = c;
        c = c->next;
        temp = nullptr;
    }
    p->firstChild = nullptr;
}

void deleteParent(ParentList &l, string judul) {
    if (l.first == nullptr) {
        cout << "[INFO] Daftar Anime kosong. Tidak ada yang dihapus.\n";
        return;
    }

    adrAnime target = findParent(l, judul);
    if (target == nullptr) {
        cout << "[GAGAL] Anime '" << judul << "' tidak ditemukan.\n";
        return;
    }

    adrAnime p = l.first;
    adrAnime prev = nullptr;
    while (p != nullptr && p != target) {
        prev = p;
        p = p->next;
    }

    string namaAsli = p->info.judul;
    deleteAllChild(p);

    if (p == l.first) {
        l.first = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;
    cout << "[SUKSES] Anime '" << namaAsli << "' beserta seluruh episodenya berhasil dihapus.\n";
}

void printParent(ParentList l) {
    if (l.first == nullptr) {
        cout << "[INFO] Daftar Anime masih kosong.\n";
        return;
    }
    cout << "\n=== DAFTAR ANIME (PARENT LIST) ===\n";
    adrAnime p = l.first;
    int i = 1;
    while (p != nullptr) {
        cout << i << ". Judul: " << p->info.judul
             << " | Genre: " << p->info.genre
             << " | Target Episode: " << p->info.totalEpisode << "\n";
        i++;
        p = p->next;
    }
}

adrEpisode findChild(adrAnime p, int nomorEpisode) {
    if (p == nullptr) {
        return nullptr;
    }
    adrEpisode c = p->firstChild;
    while (c != nullptr) {
        if (c->info.nomorEpisode == nomorEpisode) {
            return c;
        }
        c = c->next;
    }
    return nullptr;
}

void insertChild(adrAnime p, adrEpisode c) {
    if (p == nullptr) {
        cout << "[GAGAL] Parent Anime tidak valid.\n";
        c = nullptr;
        return;
    }
    if (c->info.rating < 0.0 || c->info.rating > 10.0) {
        cout << "[GAGAL] Rating tidak valid! Harus antara 0.0 sampai 10.0.\n";
        c = nullptr;
        return;
    }
    if (c->info.nomorEpisode < 1 || c->info.nomorEpisode > p->info.totalEpisode) {
        cout << "[GAGAL] Nomor episode tidak valid! Anime '" << p->info.judul
             << "' hanya memiliki total " << p->info.totalEpisode << " episode (Ep. 1 - "
             << p->info.totalEpisode << ").\n";
        c = nullptr;
        return;
    }
    int jumlahSaatIni = 0;
    adrEpisode temp = p->firstChild;
    while (temp != nullptr) {
        jumlahSaatIni++;
        temp = temp->next;
    }
    if (jumlahSaatIni >= p->info.totalEpisode) {
        cout << "[GAGAL] Daftar episode untuk '" << p->info.judul
             << "' sudah penuh (" << p->info.totalEpisode << " episode).\n";
        c = nullptr;
        return;
    }
    if (findChild(p, c->info.nomorEpisode) != nullptr) {
        cout << "[GAGAL] Episode " << c->info.nomorEpisode << " sudah terdaftar pada anime '" << p->info.judul << "'.\n";
        c = nullptr;
        return;
    }
    if (p->firstChild == nullptr || c->info.nomorEpisode < p->firstChild->info.nomorEpisode) {
        c->next = p->firstChild;
        p->firstChild = c;
    } else {
        adrEpisode q = p->firstChild;
        while (q->next != nullptr && q->next->info.nomorEpisode < c->info.nomorEpisode) {
            q = q->next;
        }
        c->next = q->next;
        q->next = c;
    }
    cout << "[SUKSES] Episode " << c->info.nomorEpisode << " ditambahkan ke '" << p->info.judul << "'.\n";
}

void deleteChild(adrAnime p, int nomorEpisode) {
    if (p == nullptr) {
        cout << "[GAGAL] Anime tidak ditemukan.\n";
        return;
    }
    if (p->firstChild == nullptr) {
        cout << "[INFO] Anime '" << p->info.judul << "' belum memiliki daftar episode.\n";
        return;
    }
    adrEpisode c = p->firstChild;
    adrEpisode prev = nullptr;
    while (c != nullptr && c->info.nomorEpisode != nomorEpisode) {
        prev = c;
        c = c->next;
    }
    if (c == nullptr) {
        cout << "[GAGAL] Episode " << nomorEpisode << " tidak ditemukan pada '" << p->info.judul << "'.\n";
        return;
    }
    if (c == p->firstChild) {
        p->firstChild = c->next;
    } else {
        prev->next = c->next;
    }
    c = nullptr;
    cout << "[SUKSES] Episode " << nomorEpisode << " berhasil dihapus dari '" << p->info.judul << "'.\n";
}

void printChild(adrAnime p) {
    if (p == nullptr) {
        cout << "[GAGAL] Anime tidak ditemukan.\n";
        return;
    }
    cout << "Daftar Episode untuk '" << p->info.judul << "':\n";
    if (p->firstChild == nullptr) {
        cout << "   -> (Belum ada episode yang tercatat)\n";
        return;
    }
    adrEpisode c = p->firstChild;
    while (c != nullptr ) {
        cout << "   -> Ep. " << c->info.nomorEpisode
             << " | \"" << c->info.judulEpisode << "\""
             << " | Rating: " << c->info.rating << " | Status: ";
        if (c->info.statusDitonton) {
            cout << "Sudah Ditonton\n";
        } else {
            cout << "Belum Ditonton\n";
        }
        c = c->next;
    }
}

void printAll(ParentList l) {
    if (l.first == nullptr) {
        cout << "\n[INFO] Struktur Multi Linked List kosong.\n";
        return;
    }
    cout << "\n======================================================\n";
    cout << "           DATA LENGKAP ANIME EPISODE TRACKER         \n";
    cout << "======================================================\n";
    adrAnime p = l.first;
    while (p != nullptr) {
        cout << "ANIME : " << p->info.judul << " (" << p->info.genre << ") - Total: " << p->info.totalEpisode << " Ep\n";
        printChild(p);
        cout << "------------------------------------------------------\n";
        p = p->next;
    }
}

void showAnimeStatistics(adrAnime p) {
    if (p == nullptr) {
        cout << "[GAGAL] Anime tidak ditemukan.\n";
        return;
    }
    int countEp = 0;
    int watchedEp = 0;
    float totalRating = 0;
    float avgRating = 0;
    float progress = 0;
    adrEpisode c = p->firstChild;
    while (c != nullptr) {
        countEp++;
        if (c->info.statusDitonton) {
            watchedEp++;
            totalRating = totalRating + c->info.rating;
        }
        c = c->next;
    }
    if (watchedEp > 0) {
        avgRating = totalRating / watchedEp;
    }
    if (p->info.totalEpisode > 0) {
        progress = (float)watchedEp / p->info.totalEpisode * 100;
    }
    cout << "\n=== STATISTIK: " << p->info.judul << " ===\n";
    cout << "Episode Tercatat : " << countEp << " episode\n";
    cout << "Sudah Ditonton   : " << watchedEp << " / " << p->info.totalEpisode << " (" << progress << "%)\n";
    cout << "Rata-rata Rating : " << avgRating << " / 10\n";
}

void updateEpisodeStatus(adrAnime p, int nomorEp, bool statusBaru, float ratingBaru) {
    if (ratingBaru < 0.0 || ratingBaru > 10.0) {
        cout << "[GAGAL] Rating tidak valid! Harus antara 0.0 sampai 10.0.\n";
        return;
    }
    adrEpisode c = findChild(p, nomorEp);
    if (c == nullptr) {
        cout << "[GAGAL] Episode tidak ditemukan.\n";
        return;
    }
    c->info.statusDitonton = statusBaru;
    c->info.rating = ratingBaru;
    cout << "[SUKSES] Status & rating Episode " << nomorEp << " berhasil diperbarui.\n";
}

void seedDataPengujian(ParentList &l) {
    insertParent(l, createParent("Frieren", "Fantasy", 28));
    insertParent(l, createParent("Dandadan", "Supernatural", 12));
    insertParent(l, createParent("Vinland_Saga", "Historical", 24));

    adrAnime p1 = findParent(l, "Frieren");
    insertChild(p1, createChild(1, "The_Journey's_End", 9.5, true));
    insertChild(p1, createChild(2, "It_Didn't_Have_to_Be_Magic", 9.0, true));
    insertChild(p1, createChild(3, "Killing_Magic", 8.8, false));

    adrAnime p2 = findParent(l, "Dandadan");
    insertChild(p2, createChild(1, "That's_How_Love_Starts", 9.2, true));
    insertChild(p2, createChild(2, "That's_a_Space_Alien", 8.9, false));
}

int inputInt(string pesan) {
    int angka;
    cout << pesan;
    while (!(cin >> angka)) {
        cout << "[ERROR] Input harus berupa angka! Silakan masukkan lagi.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        cout << pesan;
    }
    return angka;
}

float inputFloat(string pesan) {
    float angka;
    cout << pesan;
    while (!(cin >> angka)) {
        cout << "[ERROR] Input harus berupa angka desimal! Silakan masukkan lagi.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        cout << pesan;
    }
    return angka;
}
