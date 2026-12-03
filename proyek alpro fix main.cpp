#include <iostream>
#include <string>

using namespace std;

int main()
{
    int MAX_ANGGOTA = 100;
    string nama[MAX_ANGGOTA];
    int lamaTerlambat[MAX_ANGGOTA];
    int totalDenda[MAX_ANGGOTA];
    string kategoriSanksi[MAX_ANGGOTA];

    int jumlahAnggota = 0;
    int pilihanMenu;

    do
    {
        cout << endl;
        cout << "SISTEM PENGOLAHAN DATA PEMINJAMAN DAN DENDA PERPUSTAKAAN" << endl;
        cout << "1. Input Data Peminjam" << endl;
        cout << "2. Tampilkan Data dan Status Denda" << endl;
        cout << "3. Urutkan Data Keterlambatan (Sorting)" << endl;
        cout << "4. Cari Data Peminjam (Searching)" << endl;
        cout << "5. Analisis Statistik Peminjaman" << endl;
        cout << "6. Keluar Program" << endl;
        cout << "Pilih menu (1-6): ";
        cin >> pilihanMenu;

        switch (pilihanMenu)
        {
            case 1:
            {
                int n;
                cout << endl;
                cout << "INPUT DATA PEMINJAM" << endl;
                cout << "Masukkan jumlah anggota yang meminjam: ";
                cin >> n;

                if (jumlahAnggota + n > MAX_ANGGOTA || n <= 0)
                {
                    cout << "Jumlah tidak valid atau melebihi kapasitas maksimal!" << endl;
                }
                else
                {
                    for (int i = 0; i < n; i++)
                    {
                        cout << endl;
                        cout << "Data Anggota ke-" << (jumlahAnggota + 1) << endl;
                        cout << "Nama Peminjam (tanpa spasi) : ";
                        cin >> nama[jumlahAnggota];

                        do
                        {
                            cout << "Lama Keterlambatan (hari)   : ";
                            cin >> lamaTerlambat[jumlahAnggota];
                            if (lamaTerlambat[jumlahAnggota] < 0)
                            {
                                cout << "Lama keterlambatan tidak boleh kurang dari 0!" << endl;
                            }
                        }
                        while (lamaTerlambat[jumlahAnggota] < 0);

                        // Menentukan besaran denda berdasarkan lama keterlambatan (if-else)
                        if (lamaTerlambat[jumlahAnggota] == 0)
                        {
                            totalDenda[jumlahAnggota] = 0;
                        }
                        else
                        {
                            totalDenda[jumlahAnggota] = lamaTerlambat[jumlahAnggota] * 2000;
                        }

                        // Menentukan kategori keterlambatan & status sanksi (if-else if-else)
                        if (lamaTerlambat[jumlahAnggota] == 0)
                        {
                            kategoriSanksi[jumlahAnggota] = "Tepat Waktu (Tidak Ada Sanksi)";
                        }
                        else if (lamaTerlambat[jumlahAnggota] <= 3)
                        {
                            kategoriSanksi[jumlahAnggota] = "Ringan (Teguran Lisan)";
                        }
                        else if (lamaTerlambat[jumlahAnggota] <= 7)
                        {
                            kategoriSanksi[jumlahAnggota] = "Sedang (Skorsing Pinjam 1 Minggu)";
                        }
                        else
                        {
                            kategoriSanksi[jumlahAnggota] = "Berat (Blokir Kartu Anggota)";
                        }

                        jumlahAnggota++;
                    }
                    cout << "Data peminjam berhasil disimpan!" << endl;
                }
                break;
            }

            case 2:
            {
                cout << endl;
                cout << "DAFTAR DATA PEMINJAMAN DAN STATUS DENDA" << endl;
                if (jumlahAnggota == 0)
                {
                    cout << "Belum ada data peminjam yang tersimpan." << endl;
                }
                else
                {
                    for (int i = 0; i < jumlahAnggota; i++)
                    {
                        cout << (i + 1) << ". Nama: " << nama[i]
                             << " | Terlambat: " << lamaTerlambat[i] << " hari"
                             << " | Total Denda: Rp " << totalDenda[i]
                             << " | Sanksi: " << kategoriSanksi[i] << endl;
                    }
                }
                break;
            }

            case 3:
            {
                cout << endl;
                cout << "URUTKAN DATA KETERLAMBATAN (TERLAMA KE TERSINGKAT)" << endl;
                if (jumlahAnggota == 0)
                {
                    cout << "Belum ada data peminjam untuk diurutkan." << endl;
                    break;
                }

                // Bubble Sort Descending berdasarkan lama keterlambatan
                for (int i = 0; i < jumlahAnggota - 1; i++)
                {
                    for (int j = 0; j < jumlahAnggota - i - 1; j++)
                    {
                        if (lamaTerlambat[j] < lamaTerlambat[j + 1])
                        {
                            int tempHari = lamaTerlambat[j];
                            lamaTerlambat[j] = lamaTerlambat[j + 1];
                            lamaTerlambat[j + 1] = tempHari;

                            int tempDenda = totalDenda[j];
                            totalDenda[j] = totalDenda[j + 1];
                            totalDenda[j + 1] = tempDenda;

                            string tempNama = nama[j];
                            nama[j] = nama[j + 1];
                            nama[j + 1] = tempNama;

                            string tempSanksi = kategoriSanksi[j];
                            kategoriSanksi[j] = kategoriSanksi[j + 1];
                            kategoriSanksi[j + 1] = tempSanksi;
                        }
                    }
                }

                cout << "Hasil Pengurutan (Terlama ke Tersingkat):" << endl;
                for (int i = 0; i < jumlahAnggota; i++) {
                    cout << (i + 1) << ". Nama: " << nama[i]
                         << " | Terlambat: " << lamaTerlambat[i] << " hari"
                         << " | Total Denda: Rp " << totalDenda[i]
                         << " | Sanksi: " << kategoriSanksi[i] << endl;
                }
                break;
            }

            case 4:
            {
                cout << endl;
                cout << "CARI DATA PEMINJAM" << endl;
                if (jumlahAnggota == 0)
                {
                    cout << "Belum ada data peminjam." << endl;
                    break;
                }

                string cariNama;
                cout << "Masukkan nama peminjam yang dicari (tanpa spasi): ";
                cin >> cariNama;

                bool ditemukan = false;
                // Linear Search mencari nama peminjam
                for (int i = 0; i < jumlahAnggota; i++)
                {
                    if (nama[i] == cariNama)
                    {
                        cout << endl;
                        cout << "Data Peminjam Ditemukan:" << endl;
                        cout << "Nama Peminjam      : " << nama[i] << endl;
                        cout << "Lama Keterlambatan : " << lamaTerlambat[i] << " hari" << endl;
                        cout << "Total Denda        : Rp " << totalDenda[i] << endl;
                        cout << "Kategori Sanksi    : " << kategoriSanksi[i] << endl;
                        ditemukan = true;
                    }
                }

                if (!ditemukan) {
                    cout << "Data peminjam dengan nama tersebut tidak ditemukan." << endl;
                }
                break;
            }

            case 5:
            {
                cout << endl;
                cout << "ANALISIS STATISTIK PEMINJAMAN" << endl;
                if (jumlahAnggota == 0)
                {
                    cout << "Belum ada data peminjam untuk dianalisis." << endl;
                } else
                {
                    int totalHari = 0;
                    int keseluruhanDenda = 0;
                    int terlama = lamaTerlambat[0];
                    int tersingkat = lamaTerlambat[0];

                    for (int i = 0; i < jumlahAnggota; i++)
                    {
                        totalHari += lamaTerlambat[i];
                        keseluruhanDenda += totalDenda[i];

                        if (lamaTerlambat[i] > terlama)
                        {
                            terlama = lamaTerlambat[i];
                        }
                        if (lamaTerlambat[i] < tersingkat)
                        {
                            tersingkat = lamaTerlambat[i];
                        }
                    }

                    double rataRataHari = (double)totalHari / jumlahAnggota;

                    cout << "Rata-rata Hari Keterlambatan : " << rataRataHari << " hari" << endl;
                    cout << "Keterlambatan Terlama        : " << terlama << " hari" << endl;
                    cout << "Keterlambatan Tersingkat     : " << tersingkat << " hari" << endl;
                    cout << "Total Keseluruhan Denda      : Rp " << keseluruhanDenda << endl;
                }
                break;
            }

            case 6:
            {
                cout << endl;
                cout << "Terima kasih telah menggunakan Sistem Pengolahan Data Perpustakaan!" << endl;
                break;
            }

            default:
            {
                cout << endl;
                cout << "Pilihan tidak valid! Silakan masukkan angka 1 sampai 6." << endl;
                break;
            }
        }
    } while (pilihanMenu != 6);

    return 0;
}
