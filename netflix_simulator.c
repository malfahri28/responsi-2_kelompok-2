#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <windows.h>
    #define TIDUR_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define TIDUR_MS(ms) usleep((ms) * 1000)
#endif

// Kode Warna Konsol Windows
#define WARNA_MERAH   12
#define WARNA_PUTIH   15
#define WARNA_ABU      8
#define WARNA_KUNING  14
#define WARNA_HIJAU   10
#define WARNA_CYAN    11
#define WARNA_NORMAL   7

// Batas kapasitas data & nama file penyimpanan
#define MAX_VIDEO 100
#define MAX_WATCHLIST 20
#define MAX_KOLEKSI 30
#define MAX_RIWAYAT 100

#define FILE_VIDEO "videos.txt"
#define FILE_WATCHLIST "watchlists.txt"
#define FILE_RIWAYAT "riwayat.txt"

// ==========================================
// 1. STRUKTUR DATA
// ==========================================

typedef struct {
    int id;
    char judul[100];
    char kategori[50];
    int durasi;          // durasi asli film dalam menit
    float rating;        // skala 1.0 - 10.0
    int jumlahRating;    // jumlah pemberi rating untuk rata-rata kumulatif
} Video;

typedef struct {
    char namaDaftar[50];
    Video koleksiVideo[MAX_KOLEKSI];
    int jumlahVideo;
} Watchlist;

// ==========================================
// 2. DATA MEMORI & STATUS PEMUTARAN
// ==========================================

Video katalogVideo[MAX_VIDEO];
int totalVideo = 0;

Watchlist daftarWatchlist[MAX_WATCHLIST];
int totalWatchlist = 0;

Video riwayatTontonan[MAX_RIWAYAT];
int totalRiwayat = 0;

Video videoSedangDiputar;
int statusMemutar = 0; // 0 = Berhenti, 1 = Sedang Diputar

// ==========================================
// 3. FUNGSI KONTROL TERMINAL & UTILITY
// ==========================================

void aturWarna(int kodeWarna) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole != INVALID_HANDLE_VALUE) {
        SetConsoleTextAttribute(hConsole, (WORD)kodeWarna);
    }
#else
    (void)kodeWarna;
#endif
}

void aturPosisiKursor(int x, int y) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole != INVALID_HANDLE_VALUE) {
        COORD pos = {(SHORT)x, (SHORT)y};
        SetConsoleCursorPosition(hConsole, pos);
    }
#else
    (void)x; (void)y;
#endif
}

void bersihkanLayar() {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count, cellCount;
    COORD homeCoords = {0, 0};

    if (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        cellCount = csbi.dwSize.X * csbi.dwSize.Y;
        FillConsoleOutputCharacter(hConsole, ' ', cellCount, homeCoords, &count);
        FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count);
        SetConsoleCursorPosition(hConsole, homeCoords);
    } else {
        system("cls");
    }
#else
    system("clear");
#endif
}

void buangSisaTombolConsole() {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    if (hIn != INVALID_HANDLE_VALUE) {
        FlushConsoleInputBuffer(hIn);
    }
#endif
}

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void bacaString(char *tujuan, int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        size_t len = strlen(tujuan);
        if (len > 0 && tujuan[len - 1] == '\n') {
            tujuan[len - 1] = '\0';
        }
    }
}

void jedaEnter() {
    buangSisaTombolConsole();
    aturWarna(WARNA_ABU);
    printf("\nTekan [ENTER] untuk melanjutkan...");
    aturWarna(WARNA_NORMAL);
    getchar();
}

int cariIndeksKatalog(int id) {
    for (int i = 0; i < totalVideo; i++) {
        if (katalogVideo[i].id == id) return i;
    }
    return -1;
}

void keHurufKecil(const char *sumber, char *hasil) {
    int i = 0;
    while (sumber[i]) {
        hasil[i] = (char)tolower((unsigned char)sumber[i]);
        i++;
    }
    hasil[i] = '\0';
}

void sinkronkanDataVideo(Video vBaru) {
    for (int i = 0; i < totalWatchlist; i++) {
        for (int j = 0; j < daftarWatchlist[i].jumlahVideo; j++) {
            if (daftarWatchlist[i].koleksiVideo[j].id == vBaru.id) {
                daftarWatchlist[i].koleksiVideo[j] = vBaru;
            }
        }
    }
    for (int i = 0; i < totalRiwayat; i++) {
        if (riwayatTontonan[i].id == vBaru.id) {
            riwayatTontonan[i] = vBaru;
        }
    }
    if (statusMemutar && videoSedangDiputar.id == vBaru.id) {
        videoSedangDiputar = vBaru;
    }
}

// ==========================================
// 4. MANAJEMEN PENYIMPANAN FILE (FILE I/O)
// ==========================================

void simpanSemuaVideo() {
    FILE *fp = fopen(FILE_VIDEO, "w");
    if (!fp) {
        aturWarna(WARNA_MERAH);
        printf("\n [ERROR] Gagal menyimpan ke %s! Pastikan file tidak terkunci.\n", FILE_VIDEO);
        aturWarna(WARNA_NORMAL);
        return;
    }
    for (int i = 0; i < totalVideo; i++) {
        fprintf(fp, "%d|%s|%s|%d|%.2f|%d\n",
                katalogVideo[i].id, katalogVideo[i].judul,
                katalogVideo[i].kategori, katalogVideo[i].durasi,
                katalogVideo[i].rating, katalogVideo[i].jumlahRating);
    }
    fflush(fp);
    fclose(fp);
}

void simpanSemuaWatchlist() {
    FILE *fp = fopen(FILE_WATCHLIST, "w");
    if (!fp) {
        aturWarna(WARNA_MERAH);
        printf("\n [ERROR] Gagal menyimpan ke %s! Pastikan file tidak terkunci.\n", FILE_WATCHLIST);
        aturWarna(WARNA_NORMAL);
        return;
    }
    for (int i = 0; i < totalWatchlist; i++) {
        fprintf(fp, "%s|%d|", daftarWatchlist[i].namaDaftar, daftarWatchlist[i].jumlahVideo);
        for (int j = 0; j < daftarWatchlist[i].jumlahVideo; j++) {
            fprintf(fp, "%d", daftarWatchlist[i].koleksiVideo[j].id);
            if (j < daftarWatchlist[i].jumlahVideo - 1) fprintf(fp, ",");
        }
        fprintf(fp, "\n");
    }
    fflush(fp);
    fclose(fp);
}

void simpanSemuaRiwayat() {
    FILE *fp = fopen(FILE_RIWAYAT, "w");
    if (!fp) return;
    for (int i = 0; i < totalRiwayat; i++) {
        fprintf(fp, "%d|%s|%s|%d\n",
                riwayatTontonan[i].id, riwayatTontonan[i].judul,
                riwayatTontonan[i].kategori, riwayatTontonan[i].durasi);
    }
    fflush(fp);
    fclose(fp);
}

int muatSemuaVideo() {
    FILE *fp = fopen(FILE_VIDEO, "r");
    if (!fp) return 0;
    totalVideo = 0;
    char baris[256];
    while (fgets(baris, sizeof(baris), fp) && totalVideo < MAX_VIDEO) {
        Video v;
        if (sscanf(baris, "%d|%99[^|]|%49[^|]|%d|%f|%d",
                   &v.id, v.judul, v.kategori, &v.durasi, &v.rating, &v.jumlahRating) == 6) {
            katalogVideo[totalVideo++] = v;
        }
    }
    fclose(fp);
    return 1;
}

void muatSemuaWatchlist() {
    FILE *fp = fopen(FILE_WATCHLIST, "r");
    if (!fp) return;
    totalWatchlist = 0;
    char baris[512];
    while (fgets(baris, sizeof(baris), fp) && totalWatchlist < MAX_WATCHLIST) {
        size_t len = strlen(baris);
        if (len > 0 && baris[len - 1] == '\n') baris[len - 1] = '\0';

        Watchlist wl;
        wl.jumlahVideo = 0;
        char *tNama = strtok(baris, "|");
        char *tJml = strtok(NULL, "|");
        char *tIds = strtok(NULL, "|");

        if (tNama && tJml) {
            strncpy(wl.namaDaftar, tNama, sizeof(wl.namaDaftar) - 1);
            wl.namaDaftar[sizeof(wl.namaDaftar) - 1] = '\0';
            if (atoi(tJml) > 0 && tIds) {
                char *idStr = strtok(tIds, ",");
                while (idStr && wl.jumlahVideo < MAX_KOLEKSI) {
                    int idx = cariIndeksKatalog(atoi(idStr));
                    if (idx != -1) wl.koleksiVideo[wl.jumlahVideo++] = katalogVideo[idx];
                    idStr = strtok(NULL, ",");
                }
            }
            daftarWatchlist[totalWatchlist++] = wl;
        }
    }
    fclose(fp);
}

void muatSemuaRiwayat() {
    FILE *fp = fopen(FILE_RIWAYAT, "r");
    if (!fp) return;
    totalRiwayat = 0;
    char baris[256];
    while (fgets(baris, sizeof(baris), fp) && totalRiwayat < MAX_RIWAYAT) {
        int idVid;
        if (sscanf(baris, "%d", &idVid) == 1) {
            int idx = cariIndeksKatalog(idVid);
            if (idx != -1) riwayatTontonan[totalRiwayat++] = katalogVideo[idx];
        }
    }
    fclose(fp);
}

void inisialisasiProgram() {
    if (muatSemuaVideo()) {
        muatSemuaWatchlist();
        muatSemuaRiwayat();
        return;
    }

    Video awal[] = {
        {1, "Inception", "Sci-Fi", 148, 8.8f, 14},
        {2, "Interstellar", "Sci-Fi", 169, 9.2f, 15},
        {3, "The Dark Knight", "Action", 152, 9.0f, 12},
        {4, "Parasite", "Drama", 132, 8.5f, 11},
        {5, "Spider-Man: Across the Spider-Verse", "Animation", 140, 8.9f, 11},
        {6, "Avengers: Doomsday", "Sci-Fi", 150, 9.0f, 15}
    };

    int n = sizeof(awal) / sizeof(awal[0]);
    for (int i = 0; i < n; i++) katalogVideo[totalVideo++] = awal[i];

    strcpy(daftarWatchlist[0].namaDaftar, "Favorit Akhir Pekan");
    daftarWatchlist[0].koleksiVideo[0] = katalogVideo[0];
    daftarWatchlist[0].koleksiVideo[1] = katalogVideo[1];
    daftarWatchlist[0].jumlahVideo = 2;
    totalWatchlist = 1;

    simpanSemuaVideo();
    simpanSemuaWatchlist();
    simpanSemuaRiwayat();
}

// ==========================================
// 5. HEADER & ANIMASI PEMUTARAN DIAGRAM BATANG
// ==========================================

void cetakHeader(const char *subMenu) {
    bersihkanLayar();
    aturWarna(WARNA_MERAH);
    printf("================================================================================\n");
    printf("              N E T F L I X   S T R E A M I N G   S I M U L A T O R             \n");
    printf("================================================================================\n");

    if (statusMemutar) {
        aturWarna(WARNA_HIJAU);
        printf(" [NOW PLAYING] ");
        aturWarna(WARNA_PUTIH);
        printf("%s", videoSedangDiputar.judul);
        aturWarna(WARNA_ABU);
        printf(" | Kategori: %s | Durasi: %d mnt | Rating: %.1f/10\n",
               videoSedangDiputar.kategori, videoSedangDiputar.durasi, videoSedangDiputar.rating);
    } else {
        aturWarna(WARNA_ABU);
        printf(" [STATUS] Tidak ada video yang sedang diputar.\n");
    }

    aturWarna(WARNA_MERAH);
    printf("--------------------------------------------------------------------------------\n");
    aturWarna(WARNA_NORMAL);

    if (subMenu && strlen(subMenu) > 0) {
        aturWarna(WARNA_PUTIH);
        printf(" >> %s\n\n", subMenu);
        aturWarna(WARNA_NORMAL);
    }
}

void animasiPemutaranVideo(Video v) {
    videoSedangDiputar = v;
    statusMemutar = 1;

    if (totalRiwayat < MAX_RIWAYAT) {
        riwayatTontonan[totalRiwayat++] = v;
        simpanSemuaRiwayat();
    }

    int polaBatang[4][10] = {
        {2, 5, 3, 4, 1, 5, 2, 4, 3, 2},
        {4, 2, 5, 2, 4, 3, 5, 1, 4, 3},
        {1, 4, 2, 5, 3, 2, 4, 5, 2, 4},
        {3, 1, 4, 3, 5, 4, 1, 3, 5, 2}
    };

    int totalLangkah = 40;
    int langkah = 0;
    int dijeda = 0;
    int tombolPTertahan = 0;

#ifdef _WIN32
    GetAsyncKeyState('P');
    GetAsyncKeyState('S');
    GetAsyncKeyState('B');
#endif

    bersihkanLayar();

    while (langkah <= totalLangkah) {
        aturPosisiKursor(0, 0);

        int persen = (langkah * 100) / totalLangkah;
        int menitBerjalan = (v.durasi * persen) / 100;
        int frame = langkah % 4;

        aturWarna(WARNA_MERAH);
        printf("====================================================================\n");
        printf("  NETFLIX STREAMING PLAYER  -  ");
        if (dijeda) {
            aturWarna(WARNA_KUNING);
            printf("[PAUSED] \n");
        } else {
            aturWarna(WARNA_HIJAU);
            printf("[PLAYING]\n");
        }
        aturWarna(WARNA_MERAH);
        printf("====================================================================\n");

        aturWarna(WARNA_NORMAL);
        printf("  Judul    : ");
        aturWarna(WARNA_PUTIH);
        printf("%-52s\n", v.judul);

        aturWarna(WARNA_NORMAL);
        printf("  Kategori : ");
        aturWarna(WARNA_CYAN);
        printf("%-12s", v.kategori);
        aturWarna(WARNA_NORMAL);
        printf(" | Durasi: %3d mnt | Rating: ", v.durasi);
        aturWarna(WARNA_KUNING);
        printf("%.1f/10      \n", v.rating);
        aturWarna(WARNA_NORMAL);

        printf(" +----------------------------------------------------------------+\n");

        for (int baris = 5; baris >= 1; baris--) {
            printf(" |                  ");
            for (int kolom = 0; kolom < 10; kolom++) {
                int tinggi = dijeda ? 1 : polaBatang[frame][kolom];
                if (tinggi >= baris) {
                    aturWarna(WARNA_MERAH);
                    printf("|| ");
                    aturWarna(WARNA_NORMAL);
                } else {
                    printf("   ");
                }
            }
            printf("                |\n");
        }

        printf(" |                  ");
        aturWarna(WARNA_ABU);
        printf("-- -- -- -- -- -- -- -- -- --");
        aturWarna(WARNA_NORMAL);
        printf("                 |\n");
        printf(" +----------------------------------------------------------------+\n\n");

        int barTerisi = (persen * 40) / 100;
        printf("  %03d:00 [", menitBerjalan);
        for (int b = 0; b < 40; b++) {
            if (b < barTerisi) {
                aturWarna(WARNA_MERAH);
                printf("#");
            } else {
                aturWarna(WARNA_ABU);
                printf("-");
            }
        }
        aturWarna(WARNA_NORMAL);
        printf("] %03d:00 (%3d%%)  \n\n", v.durasi, persen);

        aturWarna(WARNA_ABU);
        printf("  Kontrol: ");
        aturWarna(WARNA_PUTIH);
        printf("[P]");
        aturWarna(WARNA_ABU);
        printf(" Pause/Resume  |  ");
        aturWarna(WARNA_PUTIH);
        printf("[S]");
        aturWarna(WARNA_ABU);
        printf(" Stop  |  ");
        aturWarna(WARNA_PUTIH);
        printf("[B]");
        aturWarna(WARNA_ABU);
        printf(" Kembali ke Menu   \n");
        aturWarna(WARNA_NORMAL);

        for (int cek = 0; cek < 5; cek++) {
#ifdef _WIN32
            SHORT stateP = GetAsyncKeyState('P');
            if (stateP & 0x8000) {
                if (!tombolPTertahan) {
                    dijeda = !dijeda;
                    tombolPTertahan = 1;
                    break;
                }
            } else {
                tombolPTertahan = 0;
            }

            if (GetAsyncKeyState('S') & 0x8000) {
                statusMemutar = 0;
                buangSisaTombolConsole();
                aturWarna(WARNA_MERAH);
                printf("\n  Pemutaran video '%s' dihentikan.\n", v.judul);
                aturWarna(WARNA_NORMAL);
                TIDUR_MS(800);
                return;
            }

            if (GetAsyncKeyState('B') & 0x8000) {
                statusMemutar = 1;
                buangSisaTombolConsole();
                aturWarna(WARNA_HIJAU);
                printf("\n  Video tetap diputar di latar belakang. Kembali ke menu...\n");
                aturWarna(WARNA_NORMAL);
                TIDUR_MS(700);
                return;
            }
#endif
            TIDUR_MS(50);
        }

        if (!dijeda) {
            langkah++;
        }
    }

    statusMemutar = 0;
    buangSisaTombolConsole();
    aturWarna(WARNA_HIJAU);
    printf("\n  Pemutaran '%s' selesai (100%%)!\n", v.judul);
    aturWarna(WARNA_NORMAL);
    jedaEnter();
}

// ==========================================
// 6. FITUR WAJIB
// ==========================================

void tampilkanSemuaVideo() {
    cetakHeader("KATALOG FILM TERSEDIA");
    if (totalVideo == 0) {
        printf(" Belum ada film di katalog.\n");
        jedaEnter();
        return;
    }

    printf(" %-4s | %-36s | %-12s | %-8s | %-7s\n",
           "ID", "Judul", "Kategori", "Durasi", "Rating");
    printf(" ------------------------------------------------------------------------------\n");
    for (int i = 0; i < totalVideo; i++) {
        printf(" %-4d | %-36s | ", katalogVideo[i].id, katalogVideo[i].judul);
        aturWarna(WARNA_CYAN);
        printf("%-12s", katalogVideo[i].kategori);
        aturWarna(WARNA_NORMAL);
        printf(" | %4d mnt | ", katalogVideo[i].durasi);
        aturWarna(WARNA_KUNING);
        printf("%.1f/10\n", katalogVideo[i].rating);
        aturWarna(WARNA_NORMAL);
    }
    jedaEnter();
}

void tambahVideoBaru() {
    cetakHeader("TAMBAH FILM BARU KE KATALOG");
    if (totalVideo >= MAX_VIDEO) {
        printf(" Kapasitas katalog penuh!\n");
        jedaEnter();
        return;
    }

    Video v;
    v.id = (totalVideo == 0) ? 1 : katalogVideo[totalVideo - 1].id + 1;

    printf(" Judul Film (hindari tanda '|')  : ");
    bacaString(v.judul, sizeof(v.judul));

    printf(" Kategori (Action/Drama/Sci-Fi/dll): ");
    bacaString(v.kategori, sizeof(v.kategori));

    printf(" Durasi (dalam menit)              : ");
    while (scanf("%d", &v.durasi) != 1 || v.durasi <= 0) {
        printf(" Input tidak valid. Masukkan durasi > 0: ");
        bersihkanBuffer();
    }
    bersihkanBuffer();

    printf(" Rating awal (1.0 - 10.0)          : ");
    while (scanf("%f", &v.rating) != 1 || v.rating < 1.0f || v.rating > 10.0f) {
        printf(" Input tidak valid. Masukkan rating 1.0 - 10.0: ");
        bersihkanBuffer();
    }
    bersihkanBuffer();

    v.jumlahRating = 1;
    katalogVideo[totalVideo++] = v;
    simpanSemuaVideo();

    aturWarna(WARNA_HIJAU);
    printf("\n Film '%s' (ID: %d) berhasil ditambahkan & disimpan!\n", v.judul, v.id);
    aturWarna(WARNA_NORMAL);
    jedaEnter();
}

void buatWatchlistBaru() {
    cetakHeader("BUAT DAFTAR TONTONAN (WATCHLIST) BARU");
    if (totalWatchlist >= MAX_WATCHLIST) {
        printf(" Batas maksimal watchlist tercapai!\n");
        jedaEnter();
        return;
    }

    printf(" Nama Daftar Tontonan: ");
    bacaString(daftarWatchlist[totalWatchlist].namaDaftar,
               sizeof(daftarWatchlist[totalWatchlist].namaDaftar));
    daftarWatchlist[totalWatchlist].jumlahVideo = 0;
    totalWatchlist++;
    simpanSemuaWatchlist();

    aturWarna(WARNA_HIJAU);
    printf("\n Watchlist '%s' berhasil dibuat!\n",
           daftarWatchlist[totalWatchlist - 1].namaDaftar);
    aturWarna(WARNA_NORMAL);
    jedaEnter();
}

void tambahVideoKeWatchlist() {
    cetakHeader("TAMBAHKAN FILM KE WATCHLIST");
    if (totalWatchlist == 0) {
        printf(" Belum ada watchlist. Silakan buat watchlist baru terlebih dahulu.\n");
        jedaEnter();
        return;
    }

    printf(" Daftar Watchlist Tersedia:\n");
    for (int i = 0; i < totalWatchlist; i++) {
        printf("  %d. %s (%d film)\n", i + 1,
               daftarWatchlist[i].namaDaftar, daftarWatchlist[i].jumlahVideo);
    }

    int pilihList;
    printf("\n Pilih nomor watchlist: ");
    if (scanf("%d", &pilihList) != 1 || pilihList < 1 || pilihList > totalWatchlist) {
        bersihkanBuffer();
        aturWarna(WARNA_MERAH);
        printf(" Pilihan tidak valid.\n");
        aturWarna(WARNA_NORMAL);
        jedaEnter();
        return;
    }
    bersihkanBuffer();

    Watchlist *wl = &daftarWatchlist[pilihList - 1];
    if (wl->jumlahVideo >= MAX_KOLEKSI) {
        printf(" Watchlist ini sudah penuh!\n");
        jedaEnter();
        return;
    }

    printf("\n Katalog Film:\n");
    for (int i = 0; i < totalVideo; i++) {
        printf("  [ID: %d] %s (%s | %d mnt | %.1f/10)\n",
               katalogVideo[i].id, katalogVideo[i].judul,
               katalogVideo[i].kategori, katalogVideo[i].durasi,
               katalogVideo[i].rating);
    }

    int idVid;
    printf("\n Masukkan ID Film yang ingin ditambahkan: ");
    if (scanf("%d", &idVid) != 1) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    int idx = cariIndeksKatalog(idVid);
    if (idx == -1) {
        aturWarna(WARNA_MERAH);
        printf(" Film dengan ID %d tidak ditemukan.\n", idVid);
        aturWarna(WARNA_NORMAL);
        jedaEnter();
        return;
    }

    for (int i = 0; i < wl->jumlahVideo; i++) {
        if (wl->koleksiVideo[i].id == idVid) {
            aturWarna(WARNA_KUNING);
            printf(" Film '%s' sudah ada di dalam watchlist '%s'.\n",
                   katalogVideo[idx].judul, wl->namaDaftar);
            aturWarna(WARNA_NORMAL);
            jedaEnter();
            return;
        }
    }

    wl->koleksiVideo[wl->jumlahVideo++] = katalogVideo[idx];
    simpanSemuaWatchlist();

    aturWarna(WARNA_HIJAU);
    printf("\n Film '%s' berhasil ditambahkan ke '%s'!\n",
           katalogVideo[idx].judul, wl->namaDaftar);
    aturWarna(WARNA_NORMAL);
    jedaEnter();
}

void putarVideoDariWatchlist() {
    cetakHeader("PILIH & PUTAR FILM DARI WATCHLIST");
    if (totalWatchlist == 0) {
        printf(" Belum ada watchlist tersedia.\n");
        jedaEnter();
        return;
    }

    for (int i = 0; i < totalWatchlist; i++) {
        printf("  %d. %s (%d film)\n", i + 1,
               daftarWatchlist[i].namaDaftar, daftarWatchlist[i].jumlahVideo);
    }

    int pilihList;
    printf("\n Pilih nomor watchlist: ");
    if (scanf("%d", &pilihList) != 1 || pilihList < 1 || pilihList > totalWatchlist) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    Watchlist wl = daftarWatchlist[pilihList - 1];
    if (wl.jumlahVideo == 0) {
        aturWarna(WARNA_KUNING);
        printf("\n Watchlist '%s' masih kosong.\n", wl.namaDaftar);
        aturWarna(WARNA_NORMAL);
        jedaEnter();
        return;
    }

    printf("\n Koleksi Film dalam [%s]:\n", wl.namaDaftar);
    for (int i = 0; i < wl.jumlahVideo; i++) {
        Video v = wl.koleksiVideo[i];
        printf("  %d. %s (%s | %d mnt | Rating %.1f/10)\n",
               i + 1, v.judul, v.kategori, v.durasi, v.rating);
    }

    int pilihVid;
    printf("\n Pilih nomor film yang akan diputar (1-%d): ", wl.jumlahVideo);
    if (scanf("%d", &pilihVid) != 1 || pilihVid < 1 || pilihVid > wl.jumlahVideo) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    animasiPemutaranVideo(wl.koleksiVideo[pilihVid - 1]);
}

void hentikanPemutaranVideo() {
    cetakHeader("HENTIKAN PEMUTARAN FILM");
    if (!statusMemutar) {
        printf(" Tidak ada film yang sedang diputar saat ini.\n");
    } else {
        aturWarna(WARNA_MERAH);
        printf(" Pemutaran film '%s' telah dihentikan.\n", videoSedangDiputar.judul);
        aturWarna(WARNA_NORMAL);
        statusMemutar = 0;
    }
    jedaEnter();
}

void kelolaWatchlist() {
    cetakHeader("KELOLA DAFTAR TONTONAN (EDIT & HAPUS)");
    if (totalWatchlist == 0) {
        printf(" Belum ada watchlist untuk dikelola.\n");
        jedaEnter();
        return;
    }

    for (int i = 0; i < totalWatchlist; i++) {
        printf("  %d. %s (%d film)\n", i + 1,
               daftarWatchlist[i].namaDaftar, daftarWatchlist[i].jumlahVideo);
    }

    int pilihList;
    printf("\n Pilih nomor watchlist: ");
    if (scanf("%d", &pilihList) != 1 || pilihList < 1 || pilihList > totalWatchlist) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    int idxWl = pilihList - 1;
    printf("\n Isi Watchlist [%s]:\n", daftarWatchlist[idxWl].namaDaftar);
    if (daftarWatchlist[idxWl].jumlahVideo == 0) {
        printf("  (Kosong)\n");
    } else {
        for (int i = 0; i < daftarWatchlist[idxWl].jumlahVideo; i++) {
            printf("  %d. %s (%s)\n", i + 1,
                   daftarWatchlist[idxWl].koleksiVideo[i].judul,
                   daftarWatchlist[idxWl].koleksiVideo[i].kategori);
        }
    }

    printf("\n Opsi Pengelolaan:\n");
    printf("  1. Edit Nama Watchlist\n");
    printf("  2. Hapus Satu Film dari Watchlist\n");
    printf("  3. Hapus Seluruh Watchlist\n");
    printf("  0. Kembali\n");
    printf(" Pilih aksi: ");

    int aksi;
    if (scanf("%d", &aksi) != 1) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    if (aksi == 1) {
        printf(" Masukkan nama baru watchlist: ");
        bacaString(daftarWatchlist[idxWl].namaDaftar, sizeof(daftarWatchlist[idxWl].namaDaftar));
        simpanSemuaWatchlist();
        aturWarna(WARNA_HIJAU);
        printf(" Nama watchlist berhasil diubah.\n");
        aturWarna(WARNA_NORMAL);
    } else if (aksi == 2) {
        if (daftarWatchlist[idxWl].jumlahVideo == 0) {
            printf(" Watchlist kosong.\n");
        } else {
            int noHapus;
            printf(" Nomor urut film yang dihapus (1-%d): ", daftarWatchlist[idxWl].jumlahVideo);
            if (scanf("%d", &noHapus) == 1 && noHapus >= 1 && noHapus <= daftarWatchlist[idxWl].jumlahVideo) {
                bersihkanBuffer();
                for (int i = noHapus - 1; i < daftarWatchlist[idxWl].jumlahVideo - 1; i++) {
                    daftarWatchlist[idxWl].koleksiVideo[i] = daftarWatchlist[idxWl].koleksiVideo[i + 1];
                }
                daftarWatchlist[idxWl].jumlahVideo--;
                simpanSemuaWatchlist();
                aturWarna(WARNA_HIJAU);
                printf(" Film berhasil dihapus dari watchlist.\n");
                aturWarna(WARNA_NORMAL);
            } else {
                bersihkanBuffer();
            }
        }
    } else if (aksi == 3) {
        for (int i = idxWl; i < totalWatchlist - 1; i++) {
            daftarWatchlist[i] = daftarWatchlist[i + 1];
        }
        totalWatchlist--;
        simpanSemuaWatchlist();
        aturWarna(WARNA_HIJAU);
        printf(" Watchlist berhasil dihapus.\n");
        aturWarna(WARNA_NORMAL);
    }
    jedaEnter();
}

// ==========================================
// 7. FITUR BONUS
// ==========================================

void lihatRiwayatTontonan() {
    cetakHeader("RIWAYAT FILM YANG TELAH DITONTON");
    if (totalRiwayat == 0) {
        printf(" Belum ada riwayat tontonan.\n");
        jedaEnter();
        return;
    }

    int no = 1;
    for (int i = totalRiwayat - 1; i >= 0; i--) {
        Video v = riwayatTontonan[i];
        printf("  %d. [ID: %d] %-34s | %-10s | %3d mnt | Rating %.1f/10\n",
               no++, v.id, v.judul, v.kategori, v.durasi, v.rating);
    }
    jedaEnter();
}

void cariVideo() {
    cetakHeader("CARI FILM (JUDUL / KATEGORI)");
    char kunci[100], kunciKecil[100];
    printf(" Masukkan kata kunci judul atau kategori: ");
    bacaString(kunci, sizeof(kunci));
    keHurufKecil(kunci, kunciKecil);

    int ketemu = 0;
    printf("\n Hasil pencarian '%s':\n", kunci);
    for (int i = 0; i < totalVideo; i++) {
        char jKecil[100], kKecil[50];
        keHurufKecil(katalogVideo[i].judul, jKecil);
        keHurufKecil(katalogVideo[i].kategori, kKecil);

        if (strstr(jKecil, kunciKecil) || strstr(kKecil, kunciKecil)) {
            printf("  - [ID: %d] %s | Kategori: %s | Durasi: %d mnt | Rating: %.1f/10\n",
                   katalogVideo[i].id, katalogVideo[i].judul,
                   katalogVideo[i].kategori, katalogVideo[i].durasi,
                   katalogVideo[i].rating);
            ketemu++;
        }
    }

    if (!ketemu) {
        printf(" Tidak ditemukan film yang cocok.\n");
    }
    jedaEnter();
}

void beriRatingVideo() {
    cetakHeader("BERI RATING FILM YANG TELAH DITONTON");
    if (totalRiwayat == 0) {
        printf(" Anda harus menonton film terlebih dahulu sebelum memberikan rating.\n");
        jedaEnter();
        return;
    }

    printf(" Daftar Riwayat Tontonan:\n");
    int no = 1;
    for (int i = totalRiwayat - 1; i >= 0; i--) {
        printf("  %d. [ID: %d] %s (Rating saat ini: %.1f/10)\n",
               no++, riwayatTontonan[i].id, riwayatTontonan[i].judul,
               riwayatTontonan[i].rating);
    }

    int idTarget;
    printf("\n Masukkan ID Film yang ingin diberi rating: ");
    if (scanf("%d", &idTarget) != 1) {
        bersihkanBuffer();
        return;
    }
    bersihkanBuffer();

    int pernahNonton = 0;
    for (int i = 0; i < totalRiwayat; i++) {
        if (riwayatTontonan[i].id == idTarget) {
            pernahNonton = 1;
            break;
        }
    }

    if (!pernahNonton) {
        aturWarna(WARNA_MERAH);
        printf(" Film tersebut belum ada di riwayat tontonan Anda!\n");
        aturWarna(WARNA_NORMAL);
        jedaEnter();
        return;
    }

    int idx = cariIndeksKatalog(idTarget);
    if (idx == -1) return;

    float ratingBaru;
    printf(" Masukkan rating Anda untuk '%s' (1.0 - 10.0): ", katalogVideo[idx].judul);
    while (scanf("%f", &ratingBaru) != 1 || ratingBaru < 1.0f || ratingBaru > 10.0f) {
        printf(" Rating harus di antara 1.0 hingga 10.0: ");
        bersihkanBuffer();
    }
    bersihkanBuffer();

    float totalSkor = katalogVideo[idx].rating * katalogVideo[idx].jumlahRating;
    katalogVideo[idx].jumlahRating++;
    katalogVideo[idx].rating = (totalSkor + ratingBaru) / katalogVideo[idx].jumlahRating;

    sinkronkanDataVideo(katalogVideo[idx]);
    simpanSemuaVideo();

    aturWarna(WARNA_HIJAU);
    printf("\n Rating berhasil disimpan! Rating terbaru '%s': %.1f/10.0\n",
           katalogVideo[idx].judul, katalogVideo[idx].rating);
    aturWarna(WARNA_NORMAL);
    jedaEnter();
}

// ==========================================
// 8. PROGRAM UTAMA
// ==========================================

int main() {
    int pilihan;
    inisialisasiProgram();

    do {
        buangSisaTombolConsole();
        cetakHeader("MENU UTAMA");
        printf("  1. Tampilkan Semua Film (Katalog)\n");
        printf("  2. Tambah Film Baru\n");
        printf("  3. Buat Daftar Tontonan (Watchlist) Baru\n");
        printf("  4. Tambahkan Film ke Watchlist\n");
        printf("  5. Putar Film dari Watchlist (Animasi)\n");
        printf("  6. Hentikan Pemutaran Film\n");
        printf("  7. Kelola Watchlist (Edit / Hapus)\n");
        printf("  ----------------------------------------------\n");
        printf("  8. Lihat Riwayat Tontonan\n");
        printf("  9. Cari Film (Judul / Kategori)\n");
        printf(" 10. Beri Rating Film yang Telah Ditonton\n");
        printf("  0. Keluar\n\n");
        printf("  Pilih Menu (0-10): ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1: tampilkanSemuaVideo(); break;
            case 2: tambahVideoBaru(); break;
            case 3: buatWatchlistBaru(); break;
            case 4: tambahVideoKeWatchlist(); break;
            case 5: putarVideoDariWatchlist(); break;
            case 6: hentikanPemutaranVideo(); break;
            case 7: kelolaWatchlist(); break;
            case 8: lihatRiwayatTontonan(); break;
            case 9: cariVideo(); break;
            case 10: beriRatingVideo(); break;
            case 0:
                simpanSemuaVideo();
                simpanSemuaWatchlist();
                simpanSemuaRiwayat();
                bersihkanLayar();
                aturWarna(WARNA_MERAH);
                printf("\n Terima kasih telah menggunakan Simulasi Netflix!\n\n");
                aturWarna(WARNA_NORMAL);
                break;
            default:
                break;
        }
    } while (pilihan != 0);

    return 0;
}