#include <iostream>
#include <vector>
using namespace std;

// Fungsi Shell Sort (ascending)
void shellSort(vector<int> &arr)
{
    int n = arr.size();
    // Gap dimulai dari n/2, lalu diperkecil setengahnya
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        // Lakukan insertion sort untuk setiap suburutan dengan jarak 'gap'
        for (int i = gap; i < n; i++)
        {
            int temp = arr[i];
            int j = i;
            // Geser elemen yang lebih besar dari temp ke kanan sejauh 'gap'
            while (j >= gap && arr[j - gap] > temp)
            {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

// Menampilkan isi array
void tampilArray(const vector<int> &arr)
{
    if (arr.empty())
    {
        cout << "Array masih kosong!\n";
        return;
    }
    cout << "Isi array: ";
    for (int x : arr)
        cout << x << " ";
    cout << "\n";
}

int main()
{
    vector<int> arr;
    int pilihan;

    do
    {
        cout << "\n===== MENU SHELL SORT =====\n";
        cout << "1. Input Data Array\n";
        cout << "2. Urutkan dengan Shell Sort\n";
        cout << "3. Tampilkan Array\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu (1-4): ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 1:
        {
            int n, nilai;
            cout << "Masukkan jumlah data: ";
            cin >> n;
            arr.clear();
            cout << "Masukkan " << n << " angka:\n";
            for (int i = 0; i < n; i++)
            {
                cout << "Data ke-" << i + 1 << ": ";
                cin >> nilai;
                arr.push_back(nilai);
            }
            cout << "Data berhasil dimasukkan.\n";
            break;
        }
        case 2:
            if (arr.empty())
            {
                cout << "Array kosong, silakan input data dulu!\n";
            }
            else
            {
                shellSort(arr);
                cout << "Array berhasil diurutkan (Ascending) dengan Shell Sort.\n";
            }
            break;
        case 3:
            tampilArray(arr);
            break;
        case 4:
            cout << "Terima kasih, program selesai.\n";
            break;
        default:
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 4);

    return 0;
}