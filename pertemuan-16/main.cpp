#include <iostream>
#include <vector>
#include <algorithm> // untuk sort()
using namespace std;

// ================= FUNGSI PENCARIAN =================

// Linear Search: cek satu per satu dari kiri ke kanan
int linearSearch(const vector<int> &arr, int x)
{
    for (int i = 0; i < (int)arr.size(); i++)
    {
        if (arr[i] == x)
            return i; // ketemu, kembalikan indeks
    }
    return -1; // tidak ketemu
}

// Binary Search: array HARUS terurut, bagi dua ruang pencarian
int binarySearch(vector<int> arr, int x)
{
    sort(arr.begin(), arr.end()); // pastikan terurut dulu
    int kiri = 0, kanan = (int)arr.size() - 1;

    while (kiri <= kanan)
    {
        int tengah = kiri + (kanan - kiri) / 2;
        if (arr[tengah] == x)
            return tengah; // ketemu
        if (arr[tengah] < x)
            kiri = tengah + 1; // cari di kanan
        else
            kanan = tengah - 1; // cari di kiri
    }
    return -1; // tidak ketemu
}

// ================= TAMPILKAN ARRAY =================
void tampilArray(const vector<int> &arr)
{
    cout << "Data: ";
    for (int v : arr)
        cout << v << " ";
    cout << endl;
}

// ================= PROGRAM UTAMA =================
int main()
{
    vector<int> data = {10, 20, 80, 30, 60, 50, 110, 100, 130, 170};
    int pilihan, cari, hasil;

    do
    {
        cout << "\n===== MENU PENCARIAN =====\n";
        cout << "1. Linear Search\n";
        cout << "2. Binary Search\n";
        cout << "3. Tampilkan Data\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 1:
            tampilArray(data);
            cout << "Masukkan nilai yang dicari: ";
            cin >> cari;
            hasil = linearSearch(data, cari);
            if (hasil != -1)
                cout << ">> Ditemukan di indeks " << hasil << endl;
            else
                cout << ">> Nilai tidak ditemukan\n";
            break;

        case 2:
            tampilArray(data);
            cout << "Masukkan nilai yang dicari: ";
            cin >> cari;
            hasil = binarySearch(data, cari);
            if (hasil != -1)
                cout << ">> Ditemukan di indeks " << hasil
                     << " (pada array terurut)\n";
            else
                cout << ">> Nilai tidak ditemukan\n";
            break;

        case 3:
            tampilArray(data);
            break;

        case 0:
            cout << "Program selesai. Terima kasih!\n";
            break;

        default:
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);

    return 0;
}