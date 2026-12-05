#include <iostream>
#include <vector>
using namespace std;

// ================= SELECTION SORT =================
// Prinsip: cari elemen minimum dari bagian yang belum terurut,
// lalu tukar dengan elemen paling depan bagian tersebut.
void selectionSort(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n - 1; i++)
    {
        int minIdx = i;

        // Cari indeks elemen minimum di sisa array
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[minIdx])
            {
                minIdx = j;
            }
        }

        // Tukar elemen minimum ke posisi i
        if (minIdx != i)
        {
            swap(arr[i], arr[minIdx]);
        }
    }
}

// ================= QUICK SORT =================
// Prinsip: pilih pivot, partisi array (kecil di kiri, besar di kanan),
// lalu rekursif pada subarray kiri dan kanan.
int partition(vector<int> &arr, int low, int high)
{
    int pivot = arr[high]; // pivot = elemen terakhir
    int i = low - 1;       // indeks elemen yang lebih kecil dari pivot

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int> &arr, int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);  // urutkan bagian kiri
        quickSort(arr, pi + 1, high); // urutkan bagian kanan
    }
}

// ================= UTILITAS =================
void printArray(const vector<int> &arr)
{
    for (int x : arr)
    {
        cout << x << " ";
    }
    cout << endl;
}

int main()
{
    int n;
    cout << "Masukkan jumlah elemen: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Masukkan " << n << " elemen: ";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    // Salin array agar kedua algoritma mengurutkan data awal yang sama
    vector<int> arrSelection = arr;
    vector<int> arrQuick = arr;

    selectionSort(arrSelection);
    quickSort(arrQuick, 0, arrQuick.size() - 1);

    cout << "\nHasil Selection Sort: ";
    printArray(arrSelection);

    cout << "Hasil Quick Sort    : ";
    printArray(arrQuick);

    return 0;
}