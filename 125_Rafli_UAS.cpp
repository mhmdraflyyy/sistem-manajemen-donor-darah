#include <iostream>
#include <string>
using namespace std;

struct Pendonor {
    int id;
    string nama;
    int umur;
    int beratBadan;
    string golDarah;
    string alamat;
    string tanggalMasuk;
    string statusDonor;

    Pendonor* next;
    Pendonor* nextAntrean;   
    Pendonor* nextRiwayat;   
    Pendonor* nextHash;      
    Pendonor* kiri;          
    Pendonor* kanan;         
};

Pendonor* head = nullptr;
Pendonor* depan = nullptr;
Pendonor* belakang = nullptr;
Pendonor* topRiwayat = nullptr;
Pendonor* rootBST = nullptr;

const int JUMLAH_GOL = 4;
Pendonor* tabelDarah[JUMLAH_GOL] = {nullptr, nullptr, nullptr, nullptr};
int stokDarah[JUMLAH_GOL] = {0, 0, 0, 0};

int graphDarah[JUMLAH_GOL][JUMLAH_GOL];
string namaGol[JUMLAH_GOL] = {"A", "B", "AB", "O"};

int indexGolDarah(string gol) {
    if (gol == "A" || gol == "a") return 0;
    if (gol == "B" || gol == "b") return 1;
    if (gol == "AB" || gol == "ab" || gol == "Ab" || gol == "aB") return 2;
    if (gol == "O" || gol == "o") return 3;
    return -1;
}

bool idSudahAda(int idCari) {
    Pendonor* bantu = head;

    while (bantu != nullptr) {
        if (bantu->id == idCari) {
            return true;
        }

        bantu = bantu->next;
    }

    return false;
}

string formatTanggal(string tanggal) {
    if (tanggal.length() != 8) {
        return tanggal;
    }

    string tahun = tanggal.substr(0, 4);
    string bulan = tanggal.substr(4, 2);
    string hari = tanggal.substr(6, 2);

    return hari + "-" + bulan + "-" + tahun;
}

void tampilkanSatuPendonor(Pendonor* p) {
    cout << "ID             : " << p->id << endl;
    cout << "Nama           : " << p->nama << endl;
    cout << "Umur           : " << p->umur << endl;
    cout << "Berat Badan    : " << p->beratBadan << endl;
    cout << "Golongan Darah : " << p->golDarah << endl;
    cout << "Alamat         : " << p->alamat << endl;
    cout << "Tanggal Masuk  : " << formatTanggal(p->tanggalMasuk) << endl;
    cout << "Status Donor   : " << p->statusDonor << endl;
    cout << "----------------------------------" << endl;
}

void tambahkanAntreanDonor(Pendonor* baru) {
    baru->nextAntrean = nullptr;

    if (depan == nullptr) {
        depan = baru;
        belakang = baru;
    } else {
        belakang->nextAntrean = baru;
        belakang = baru;
    }
}

void tambahkankeTabelGolDarah(Pendonor* baru) {
    int index = indexGolDarah(baru->golDarah);

    if (index == -1) {
        return;
    }

    baru->nextHash = tabelDarah[index];
    tabelDarah[index] = baru;
}

Pendonor* tambahkanKeBSTBerdasarkanID(Pendonor* root, Pendonor* baru) {
    if (root == nullptr) {
        return baru;
    }

    if (baru->id < root->id) {
        root->kiri = tambahkanKeBSTBerdasarkanID(root->kiri, baru);
    } else {
        root->kanan = tambahkanKeBSTBerdasarkanID(root->kanan, baru);
    }

    return root;
}

void tampilkanDataBerdasarkanID(Pendonor* root) {
    if (root == nullptr) {
        return;
    }

    tampilkanDataBerdasarkanID(root->kiri);
    tampilkanSatuPendonor(root);
    tampilkanDataBerdasarkanID(root->kanan);
}

void tambahkanRiwayatDonor(Pendonor* p, string status) {
    p->statusDonor = status;
    p->nextRiwayat = topRiwayat;
    topRiwayat = p;
}

void tambahPendonor() {
    Pendonor* baru = new Pendonor();

    cout << "Masukkan ID Pendonor: ";
    cin >> baru->id;

    while (idSudahAda(baru->id)) {
        cout << "ID sudah digunakan. Masukkan ID lain: ";
        cin >> baru->id;
    }

    cin.ignore();

    cout << "Masukkan Nama: ";
    getline(cin, baru->nama);

    cout << "Masukkan Umur: ";
    cin >> baru->umur;

    cout << "Masukkan Berat Badan: ";
    cin >> baru->beratBadan;

    cout << "Masukkan Golongan Darah (A/B/AB/O): ";
    cin >> baru->golDarah;

    while (indexGolDarah(baru->golDarah) == -1) {
        cout << "Golongan darah tidak valid. Masukkan hanya A/B/AB/O: ";
        cin >> baru->golDarah;
    }

    baru->golDarah = namaGol[indexGolDarah(baru->golDarah)];

    cin.ignore();

    cout << "Masukkan Alamat: ";
    getline(cin, baru->alamat);

    cout << "Masukkan Tanggal Masuk (YYYYMMDD): ";
    cin >> baru->tanggalMasuk;

    baru->statusDonor = "Menunggu donor";
    baru->next = nullptr;
    baru->nextAntrean = nullptr;
    baru->nextRiwayat = nullptr;
    baru->nextHash = nullptr;
    baru->kiri = nullptr;
    baru->kanan = nullptr;

    if (head == nullptr) {
        head = baru;
    } else {
        Pendonor* bantu = head;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }

    tambahkanAntreanDonor(baru);
    tambahkankeTabelGolDarah(baru);
    rootBST = tambahkanKeBSTBerdasarkanID(rootBST, baru);

    cout << "Pendonor berhasil ditambahkan." << endl;
}

void tampilkanSemuaPendonor() {
    if (head == nullptr) {
        cout << "Data pendonor masih kosong." << endl;
        return;
    }

    cout << "===== DATA PENDONOR =====" << endl;

    Pendonor* bantu = head;

    while (bantu != nullptr) {
        tampilkanSatuPendonor(bantu);
        bantu = bantu->next;
    }
}

void cariPendonorById() {
    int idCari;

    cout << "Masukkan ID yang dicari: ";
    cin >> idCari;

    Pendonor* bantu = head;

    while (bantu != nullptr) {
        if (bantu->id == idCari) {
            cout << "Data ditemukan:" << endl;
            tampilkanSatuPendonor(bantu);
            return;
        }

        bantu = bantu->next;
    }

    cout << "Data dengan ID tersebut tidak ditemukan." << endl;
}

void cariPendonorByGolDarah() {
    string gol;

    cout << "Masukkan golongan darah yang dicari: ";
    cin >> gol;

    int index = indexGolDarah(gol);

    if (index == -1) {
        cout << "Golongan darah tidak valid." << endl;
        return;
    }

    Pendonor* bantu = tabelDarah[index];

    if (bantu == nullptr) {
        cout << "Tidak ada pendonor dengan golongan darah tersebut." << endl;
        return;
    }

    cout << "===== HASIL PENCARIAN GOLONGAN DARAH " << namaGol[index] << " =====" << endl;

    while (bantu != nullptr) {
        tampilkanSatuPendonor(bantu);
        bantu = bantu->nextHash;
    }
}

bool cekperluTukarData(Pendonor* a, Pendonor* b, int mode) {
    if (mode == 1) {
        return a->umur > b->umur;
    } else if (mode == 2) {
        return a->tanggalMasuk > b->tanggalMasuk;
    } else if (mode == 3) {
        return indexGolDarah(a->golDarah) > indexGolDarah(b->golDarah);
    }

    return false;
}

void sortingPendonor(int mode) {
    if (head == nullptr || head->next == nullptr) {
        return;
    }

    bool terjadiPertukaran;

    do {
        terjadiPertukaran = false;
        Pendonor** posisi = &head;

        while ((*posisi)->next != nullptr) {
            Pendonor* pertama = *posisi;
            Pendonor* kedua = pertama->next;

            if (cekperluTukarData(pertama, kedua, mode)) {
                pertama->next = kedua->next;
                kedua->next = pertama;
                *posisi = kedua;
                terjadiPertukaran = true;
            }

            posisi = &((*posisi)->next);
        }

    } while (terjadiPertukaran);
}

void tampilkanAntrean() {
    if (depan == nullptr) {
        cout << "Antrean donor kosong." << endl;
        return;
    }

    cout << "===== ANTREAN DONOR =====" << endl;

    Pendonor* bantu = depan;

    while (bantu != nullptr) {
        cout << "ID: " << bantu->id
             << " | Nama: " << bantu->nama
             << " | Golongan: " << bantu->golDarah << endl;

        bantu = bantu->nextAntrean;
    }
}

void tampilkanStok() {
    cout << "===== STOK DARAH =====" << endl;
    cout << "A  : " << stokDarah[0] << " kantong" << endl;
    cout << "B  : " << stokDarah[1] << " kantong" << endl;
    cout << "AB : " << stokDarah[2] << " kantong" << endl;
    cout << "O  : " << stokDarah[3] << " kantong" << endl;
}

void tampilkanRiwayat() {
    if (topRiwayat == nullptr) {
        cout << "Riwayat donor masih kosong." << endl;
        return;
    }

    cout << "===== RIWAYAT DONOR =====" << endl;

    Pendonor* bantu = topRiwayat;

    while (bantu != nullptr) {
        cout << "Nama: " << bantu->nama
             << " | Golongan: " << bantu->golDarah
             << " | Status: " << bantu->statusDonor << endl;

        bantu = bantu->nextRiwayat;
    }
}

void prosesDonor() {
    if (depan == nullptr) {
        cout << "Antrean donor masih kosong." << endl;
        return;
    }

    while (depan != nullptr) {
        Pendonor* proses = depan;

        cout << "===== DATA PENDONOR YANG AKAN DIPROSES =====" << endl;
        tampilkanSatuPendonor(proses);

        char konfirmasi;

        cout << "Proses donor untuk pendonor ini? (Y/N): ";
        cin >> konfirmasi;

        while (konfirmasi != 'Y' && konfirmasi != 'y' &&
               konfirmasi != 'N' && konfirmasi != 'n') {
            cout << "Input tidak valid. Masukkan Y untuk proses atau N untuk berhenti: ";
            cin >> konfirmasi;
        }

        if (konfirmasi == 'N' || konfirmasi == 'n') {
            cout << "Proses donor dihentikan." << endl;
            break;
        }

        depan = depan->nextAntrean;

        if (depan == nullptr) {
            belakang = nullptr;
        }

        proses->nextAntrean = nullptr;

        cout << "Memproses donor atas nama: " << proses->nama << endl;

        if (proses->umur >= 17 && proses->beratBadan >= 45) {
            int index = indexGolDarah(proses->golDarah);

            if (index != -1) {
                stokDarah[index]++;
            }

            tambahkanRiwayatDonor(proses, "Berhasil donor");
            cout << "Donor berhasil. Stok darah bertambah." << endl;
        } else {
            tambahkanRiwayatDonor(proses, "Ditolak donor");
            cout << "Donor ditolak. Syarat umur minimal 17 tahun dan berat badan minimal 45 kg." << endl;
        }

        cout << endl;
    }

    if (depan == nullptr) {
        cout << "Semua antrean donor sudah selesai diproses." << endl;
    }
}

void aturKecocokanGolDarah() {
    for (int i = 0; i < JUMLAH_GOL; i++) {
        for (int j = 0; j < JUMLAH_GOL; j++) {
            graphDarah[i][j] = 0;
        }
    }

    graphDarah[0][0] = 1;
    graphDarah[0][3] = 1;

    graphDarah[1][1] = 1;
    graphDarah[1][3] = 1;

    graphDarah[2][2] = 1;
    graphDarah[2][0] = 1;
    graphDarah[2][1] = 1;
    graphDarah[2][3] = 1;

    graphDarah[3][3] = 1;
}

void TampilkanGolonganDarahCocok(int index, bool dikunjungi[]) {
    dikunjungi[index] = true;
    cout << "- " << namaGol[index] << endl;

    for (int i = 0; i < JUMLAH_GOL; i++) {
        if (graphDarah[index][i] == 1 && dikunjungi[i] == false) {
            TampilkanGolonganDarahCocok(i, dikunjungi);
        }
    }
}

void cekKecocokanDarah() {
    string gol;

    cout << "Masukkan golongan darah yang dibutuhkan: ";
    cin >> gol;

    int index = indexGolDarah(gol);

    if (index == -1) {
        cout << "Golongan darah tidak valid." << endl;
        return;
    }

    bool dikunjungi[JUMLAH_GOL] = {false, false, false, false};

    cout << "Golongan darah yang cocok untuk kebutuhan " << namaGol[index] << ":" << endl;
    TampilkanGolonganDarahCocok(index, dikunjungi);
}


int main() {

    aturKecocokanGolDarah();

    int pilihanUtama = -1;

    while (pilihanUtama != 0) {
        cout << "===== BLOODCARE =====" << endl;
        cout << "1. Tambah Pendonor" << endl;
        cout << "2. Proses Donor" << endl;
        cout << "3. Lihat Data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihanUtama;

        if (pilihanUtama == 1) {
            tambahPendonor();

        } else if (pilihanUtama == 2) {
            prosesDonor();

        } else if (pilihanUtama == 3) {
            int pilihanLihat = -1;

            while (pilihanLihat != 0) {
                cout << "===== LIHAT DATA =====" << endl;
                cout << "1. Tampilkan seluruh data pendonor" << endl;
                cout << "2. Cari pendonor" << endl;
                cout << "3. Tampilkan status donor" << endl;
                cout << "4. Cek kecocokan golongan darah" << endl;
                cout << "0. Kembali" << endl;
                cout << "Pilihan: ";
                cin >> pilihanLihat;

                if (pilihanLihat == 1) {
                    int pilihanTampil = -1;

                    cout << "===== DATA PENDONOR =====" << endl;
                    tampilkanSemuaPendonor();

                    while (pilihanTampil != 0) {
                        cout << "===== MENU URUTKAN DATA =====" << endl;

                        cout << "1. Urutkan berdasarkan umur" << endl;
                        cout << "2. Urutkan berdasarkan tanggal masuk" << endl;
                        cout << "3. urutkan berdasarkan golongan darah" << endl;
                        cout << "4. lihat data berdasarkan ID" << endl;
                        cout << "0. Kembali" << endl;
                        cout << "Pilihan: ";
                        cin >> pilihanTampil;

                        if (pilihanTampil == 1) {
                            sortingPendonor(1);
                            cout << "Data berhasil diurutkan berdasarkan umur." << endl;
                            tampilkanSemuaPendonor();

                        } else if (pilihanTampil == 2) {
                            sortingPendonor(2);
                            cout << "Data berhasil diurutkan berdasarkan tanggal masuk." << endl;
                            tampilkanSemuaPendonor();

                        } else if (pilihanTampil == 3) {
                            sortingPendonor(3);
                            cout << "Data berhasil diurutkan berdasarkan golongan darah." << endl;
                            tampilkanSemuaPendonor();

                        } else if (pilihanTampil == 4) {
                            cout << "===== DATA PENDONOR BERDASARKAN ID =====" << endl;
                            
                            if (rootBST == nullptr) {
                                cout << "Data masih kosong." << endl;
                            } else {
                                tampilkanDataBerdasarkanID(rootBST);
                            }
                            
                        } else if (pilihanTampil == 0) {
                            cout << "Kembali ke menu lihat data..." << endl;

                        } else {
                            cout << "Pilihan tidak valid." << endl;
                        }
                    }

                } else if (pilihanLihat == 2) {
                    int pilihanCari = -1;

                    while (pilihanCari != 0) {
                        cout << "===== CARI PENDONOR =====" << endl;
                        cout << "1. Cari berdasarkan ID" << endl;
                        cout << "2. Cari berdasarkan golongan darah" << endl;
                        cout << "0. Kembali" << endl;
                        cout << "Pilihan: ";
                        cin >> pilihanCari;

                        if (pilihanCari == 1) {
                            cariPendonorById();

                        } else if (pilihanCari == 2) {
                            cariPendonorByGolDarah();

                        } else if (pilihanCari == 0) {
                            cout << "Kembali ke menu lihat data..." << endl;

                        } else {
                            cout << "Pilihan tidak valid." << endl;
                        }
                    }

                } else if (pilihanLihat == 3) {
                    int pilihanStatus = -1;

                    while (pilihanStatus != 0) {
                        cout << "===== STATUS DONOR =====" << endl;
                        cout << "1. Tampilkan antrean donor" << endl;
                        cout << "2. Tampilkan stok darah" << endl;
                        cout << "3. Tampilkan riwayat donor" << endl;
                        cout << "0. Kembali" << endl;
                        cout << "Pilihan: ";
                        cin >> pilihanStatus;

                        if (pilihanStatus == 1) {
                            tampilkanAntrean();

                        } else if (pilihanStatus == 2) {
                            tampilkanStok();

                        } else if (pilihanStatus == 3) {
                            tampilkanRiwayat();

                        } else if (pilihanStatus == 0) {
                            cout << "Kembali ke menu lihat data..." << endl;

                        } else {
                            cout << "Pilihan tidak valid." << endl;
                        }
                    }

                } else if (pilihanLihat == 4) {
                    cekKecocokanDarah();

                } else if (pilihanLihat == 0) {
                    cout << "Kembali ke menu utama..." << endl;

                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }

        } else if (pilihanUtama == 0) {
            cout << "Program selesai." << endl;

        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}