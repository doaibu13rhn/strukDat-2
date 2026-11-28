// bubble_sort_animasi.cpp
// Kompilasi:  g++ -std=c++17 -O2 bubble_sort_animasi.cpp -o bubble
#include <iostream>
#include <vector>
#include <random>
#include <thread>
#include <chrono>
#include <string>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ---------------- konfigurasi ----------------
const int N = 32;     // jumlah batang
const int MAXH = 18;  // tinggi maksimum (baris)
const int DELAY = 15; // ms per frame -> kecilkan kalau mau lebih ngebut
// ---------------------------------------------

const string RESET = "\x1b[0m";
const string CYAN = "\x1b[36m";
const string RED = "\x1b[91m";
const string GREEN = "\x1b[92m";
const string YELL = "\x1b[93m";
const string DIM = "\x1b[90m";

void enableANSI()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

int heightOf(int val)
{ // nilai 1..N -> tinggi 1..MAXH
    return 1 + (val - 1) * (MAXH - 1) / (N - 1);
}

void sleepMs(int ms)
{
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// Gambar satu frame penuh, lalu flush sekaligus (biar tidak berkedip)
void draw(const vector<int> &v, int a, int b, int sortedFrom,
          long long cmp, long long swp, const string &msg)
{
    string f;
    f += "\x1b[H"; // kursor ke pojok kiri atas

    // --- baris status ---
    f += YELL + msg + RESET + "\x1b[K\n";
    f += DIM + "cmp = " + RESET + to_string(cmp) + DIM + "   swap = " + RESET + to_string(swp) + DIM + "   (merah = dibandingkan, hijau = sudah terurut)" + RESET + "\x1b[K\n";

    // --- batang ---
    for (int row = MAXH - 1; row >= 0; --row)
    {
        for (int i = 0; i < N; ++i)
        {
            const string &c = (i == a || i == b)  ? RED
                              : (i >= sortedFrom) ? GREEN
                                                  : CYAN;
            if (heightOf(v[i]) > row)
                f += c + "\u2588"; // █
            else
                f += " ";
        }
        f += RESET + "\x1b[K\n";
    }

    // --- garis dasar ---
    f += DIM;
    for (int i = 0; i < N; ++i)
        f += "\u2500"; // ─
    f += RESET + "\x1b[K\n";

    cout << f << flush;
}

void bubbleSortAnimated(vector<int> &v)
{
    const int n = (int)v.size();
    long long cmp = 0, swp = 0;
    int sortedFrom = n; // belum ada yang terurut

    for (int pass = 0; pass < n - 1; ++pass)
    {
        bool swapped = false;

        for (int j = 0; j < n - 1 - pass; ++j)
        {
            ++cmp;
            draw(v, j, j + 1, sortedFrom, cmp, swp,
                 "Bandingkan v[" + to_string(j) + "] vs v[" + to_string(j + 1) + "]");
            sleepMs(DELAY);

            if (v[j] > v[j + 1])
            {
                swap(v[j], v[j + 1]);
                ++swp;
                draw(v, j, j + 1, sortedFrom, cmp, swp, ">> TUKAR!");
                sleepMs(DELAY);
                swapped = true;
            }
        }

        sortedFrom = n - 1 - pass; // yang terbesar sudah "mengapung" ke kanan
        draw(v, -1, -1, sortedFrom, cmp, swp,
             "Pass " + to_string(pass + 1) + " selesai");
        sleepMs(DELAY);

        if (!swapped)
        { // tidak ada tukar = sudah rapi, stop lebih awal
            sortedFrom = 0;
            break;
        }
    }

    sortedFrom = 0;
    draw(v, -1, -1, sortedFrom, cmp, swp, "SELESAI - data terurut!");
}

int main()
{
    enableANSI();

    vector<int> v(N);
    for (int i = 0; i < N; ++i)
        v[i] = i + 1;

    mt19937 rng(random_device{}());
    shuffle(v.begin(), v.end(), rng);

    cout << "\x1b[2J"; // bersihkan layar sekali di awal
    draw(v, -1, -1, N, 0, 0, "Bubble Sort - data awal acak");
    sleepMs(700);

    bubbleSortAnimated(v);

    cout << "\n";
    return 0;
}