#ifndef TUBES_H
#define TUBES_H
#include <iostream>
#include <string>

using namespace std;

struct InfotypeEpisode {
    int nomorEpisode;
    string judulEpisode;
    float rating;
    bool statusDitonton;
};

struct ElmEpisode {
    InfotypeEpisode info;
    ElmEpisode* next;
};

typedef ElmEpisode* adrEpisode;
struct InfotypeAnime {
    string judul;
    string genre;
    int totalEpisode;
};

struct ElmAnime {
    InfotypeAnime info;
    ElmAnime* next;
    adrEpisode firstChild;
};

typedef ElmAnime* adrAnime;
struct ParentList {
    adrAnime first;
};

void createList(ParentList &l);
adrAnime createParent(string judul, string genre, int totalEpisode);
adrEpisode createChild(int nomor, string judulEp, float rating, bool status);
string ubahKeHurufKecil(string s);
adrAnime findParent(ParentList l, string judul);
void insertParent(ParentList &l, adrAnime p);
void deleteAllChild(adrAnime p);
void deleteParent(ParentList &l, string judul);
void printParent(ParentList l);
adrEpisode findChild(adrAnime p, int nomorEpisode);
void insertChild(adrAnime p, adrEpisode c);
void deleteChild(adrAnime p, int nomorEpisode);
void printChild(adrAnime p);
void printAll(ParentList l);
void showAnimeStatistics(adrAnime p);
void updateEpisodeStatus(adrAnime p, int nomorEp, bool statusBaru, float ratingBaru);
void seedDataPengujian(ParentList &l);
int inputInt(string pesan);
float inputFloat(string pesan);
#endif
