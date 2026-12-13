#include "TUBES1.h"

int main() {
    ParentList l;
    createList(l);

    int pilihan = -1;
    string judul, genre, judulEp;
    int total, noEp, statusInt;
    float rating;
    adrAnime p;
    adrEpisode c;

    while (pilihan != 0) {
        cout << "\n=== MENU ANIME EPISODE TRACKER ===\n";
        cout << "1. Muat Data Uji Otomatis\n";
        cout << "2. Tambah Anime (insertParent)\n";
        cout << "3. Tambah Episode ke Anime (insertChild)\n";
        cout << "4. Tampilkan Semua Anime & Episode (printAll)\n";
        cout << "5. Cari Anime (findParent)\n";
        cout << "6. Cari Episode pada Anime (findChild)\n";
        cout << "7. Hapus Episode dari Anime (deleteChild)\n";
        cout << "8. Hapus Anime (deleteParent)\n";
        cout << "9. Lihat Statistik & Progres Anime\n";
        cout << "10. Update Status & Rating Episode\n";
        cout << "0. Keluar\n";
        pilihan = inputInt("Pilih menu: ");

        if (pilihan == 1) {
            seedDataPengujian(l);
        } else if (pilihan == 2) {
            cout << "Judul Anime (gunakan _ untuk spasi)   : "; cin >> judul;
            cout << "Genre (gunakan _ untuk spasi)         : "; cin >> genre;
            total = inputInt("Total Episode (minimal 1)             : ");
            while (total < 1) {
                cout << "[GAGAL] Total episode tidak boleh 0 atau negatif!\n";
                total = inputInt("Masukkan Total Episode lagi (min. 1)  : ");
            }
            insertParent(l, createParent(judul, genre, total));
        } else if (pilihan == 3) {
            cout << "Judul Anime Tujuan (gunakan _ untuk spasi) : "; cin >> judul;
            p = findParent(l, judul);
            if (p != NULL) {
                noEp = inputInt("Nomor Episode (1-" + to_string(p->info.totalEpisode) + ")                        : ");
                cout << "Judul Episode (gunakan _ untuk spasi)      : "; cin >> judulEp;
                rating = inputFloat("Rating (0.0-10.0)                          : ");
                while (rating < 0.0 || rating > 10.0) {
                    cout << "[GAGAL] Rating harus di antara 0.0 sampai 10.0!\n";
                    rating = inputFloat("Masukkan Rating lagi (0.0-10.0)            : ");
                }
                statusInt = inputInt("Sudah Ditonton? (1=Ya, 0=Belum)            : ");
                while (statusInt != 0 && statusInt != 1) {
                    cout << "[GAGAL] Pilihan hanya 1 (Ya) atau 0 (Belum)!\n";
                    statusInt = inputInt("Sudah Ditonton? (1=Ya, 0=Belum)            : ");
                }
                insertChild(p, createChild(noEp, judulEp, rating, statusInt == 1));
            } else {
                cout << "[GAGAL] Anime tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            printAll(l);
        } else if (pilihan == 5) {
            cout << "Masukkan Judul Anime (gunakan _ untuk spasi): "; cin >> judul;
            p = findParent(l, judul);
            if (p != NULL) {
                cout << "[DITEMUKAN] " << p->info.judul << " | Genre: " << p->info.genre
                     << " | Total Ep: " << p->info.totalEpisode << "\n";
                printChild(p);
            } else {
                cout << "[TIDAK DITEMUKAN] Anime tidak ada.\n";
            }
        } else if (pilihan == 6) {
            cout << "Masukkan Judul Anime (gunakan _ untuk spasi) : "; cin >> judul;
            p = findParent(l, judul);
            if (p != NULL) {
                noEp = inputInt("Nomor Episode dicari : ");
                c = findChild(p, noEp);
                if (c != NULL) {
                    cout << "[DITEMUKAN] Ep. " << c->info.nomorEpisode << ": " << c->info.judulEpisode
                         << " (Rating: " << c->info.rating << ")\n";
                } else {
                    cout << "[TIDAK DITEMUKAN] Episode tidak ada.\n";
                }
            } else {
                cout << "[TIDAK DITEMUKAN] Anime tidak ada.\n";
            }
        } else if (pilihan == 7) {
            cout << "Masukkan Judul Anime (gunakan _ untuk spasi)  : "; cin >> judul;
            p = findParent(l, judul);
            if (p != NULL) {
                noEp = inputInt("Nomor Episode dihapus : ");
                deleteChild(p, noEp);
            } else {
                cout << "[TIDAK DITEMUKAN] Anime tidak ada.\n";
            }
        } else if (pilihan == 8) {
            cout << "Masukkan Judul Anime yang akan dihapus (gunakan _ untuk spasi): "; cin >> judul;
            deleteParent(l, judul);
        } else if (pilihan == 9) {
            cout << "Masukkan Judul Anime (gunakan _ untuk spasi): "; cin >> judul;
            showAnimeStatistics(findParent(l, judul));
        } else if (pilihan == 10) {
            cout << "Masukkan Judul Anime (gunakan _ untuk spasi) : "; cin >> judul;
            p = findParent(l, judul);
            if (p != NULL) {
                noEp = inputInt("Nomor Episode              : ");
                if (findChild(p, noEp) != NULL) {
                    statusInt = inputInt("Status Baru (1=Ya, 0=Belum): ");
                    while (statusInt != 0 && statusInt != 1) {
                        cout << "[GAGAL] Pilihan hanya 1 (Ya) atau 0 (Belum)!\n";
                        statusInt = inputInt("Status Baru (1=Ya, 0=Belum): ");
                    }
                    rating = inputFloat("Rating Baru (0.0-10.0)     : ");
                    while (rating < 0.0 || rating > 10.0) {
                        cout << "[GAGAL] Rating harus di antara 0.0 sampai 10.0!\n";
                        rating = inputFloat("Masukkan Rating Baru (0.0-10.0): ");
                    }
                    updateEpisodeStatus(p, noEp, statusInt == 1, rating);
                } else {
                    cout << "[GAGAL] Episode tidak ditemukan.\n";
                }
            } else {
                cout << "[TIDAK DITEMUKAN] Anime tidak ada.\n";
            }
        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}
