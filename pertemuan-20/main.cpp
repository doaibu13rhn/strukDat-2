#include <iostream>
#include <vector>
using namespace std;

// Fungsi untuk menggabungkan dua sub-array
void merge(vector<int> &arr, int kiri, int tengah, int kanan)
{
    int n1 = tengah - kiri + 1;
    int n2 = kanan - tengah;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[kiri + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[tengah + 1 + j];

    int i = 0, j = 0, k = kiri;
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Fungsi rekursif Merge Sort
void mergeSort(vector<int> &arr, int kiri, int kanan)
{
    if (kiri < kanan)
    {
        int tengah = kiri + (kanan - kiri) / 2;
        mergeSort(arr, kiri, tengah);
        mergeSort(arr, tengah + 1, kanan);
        merge(arr, kiri, tengah, kanan);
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
        cout << "\n===== MENU MERGE SORT =====\n";
        cout << "1. Input Data Array\n";
        cout << "2. Urutkan dengan Merge Sort\n";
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
                mergeSort(arr, 0, arr.size() - 1);
                cout << "Array berhasil diurutkan (Ascending).\n";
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