// insertion_sort_animasi.cpp
// Kompilasi:  g++ -std=c++17 -O2 insertion_sort_animasi.cpp -o insertion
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
const int DELAY = 15; // ms per frame
// ---------------------------------------------

const string RESET = "\x1b[0m";
const string CYAN = "\x1b[36m";  // belum terurut
const string RED = "\x1b[91m";   // sedang dibanding / digeser
const string GREEN = "\x1b[92m"; // prefix yang sudah terurut
const string YELL = "\x1b[93m";  // teks status
const string MAG = "\x1b[95m";   // posisi key / tempat sisip
const string DIM = "\x1b[90m";   // teks redup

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
{
    return 1 + (val - 1) * (MAXH - 1) / (N - 1);
}

void sleepMs(int ms)
{
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// cmpIdx   : indeks yang sedang dibandingkan / digeser (merah)
// insIdx   : posisi tempat key akan disisipkan (magenta)
// sortedEnd: panjang prefix yang sudah terurut (hijau)
// keyVal   : nilai key saat ini (0 = tidak ada key aktif)
void draw(const vector<int> &v, int cmpIdx, int insIdx, int sortedEnd,
          int keyVal, long long cmp, long long shifts, const string &msg)
{
    string f;
    f += "\x1b[H"; // kursor ke pojok kiri atas
    f += YELL + msg + RESET + "\x1b[K\n";

    string keyStr = (keyVal == 0) ? "-" : to_string(keyVal);
    f += DIM + "cmp = " + RESET + to_string(cmp) + DIM + "   shift = " + RESET + to_string(shifts) + DIM + "   key = " + RESET + keyStr + DIM + "   (merah = dibanding/digeser, magenta = posisi sisip, hijau = terurut)" + RESET + "\x1b[K\n";

    // --- batang ---
    for (int row = MAXH - 1; row >= 0; --row)
    {
        for (int i = 0; i < N; ++i)
        {
            const string &c = (i == cmpIdx && cmpIdx >= 0)   ? RED
                              : (i == insIdx && insIdx >= 0) ? MAG
                              : (i < sortedEnd)              ? GREEN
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

void insertionSortAnimated(vector<int> &v)
{
    const int n = (int)v.size();
    long long cmp = 0, shifts = 0;

    // Elemen pertama (indeks 0) dianggap sudah terurut
    draw(v, -1, -1, 1, 0, cmp, shifts, "Insertion Sort - data awal acak");
    sleepMs(700);

    for (int i = 1; i < n; ++i)
    {
        int key = v[i];
        int j = i - 1;

        draw(v, -1, i, i, key, cmp, shifts,
             "Ambil key = " + to_string(key) + " dari indeks " + to_string(i));
        sleepMs(DELAY);

        // Geser elemen yang lebih besar dari key ke kanan
        while (j >= 0)
        {
            ++cmp;
            draw(v, j, -1, i, key, cmp, shifts,
                 "Bandingkan v[" + to_string(j) + "]=" + to_string(v[j]) + " dengan key=" + to_string(key));
            sleepMs(DELAY);

            if (v[j] <= key)
                break; // posisi ketemu, berhenti geser

            v[j + 1] = v[j];
            ++shifts;
            draw(v, j, j + 1, i, key, cmp, shifts,
                 "Geser v[" + to_string(j) + "]=" + to_string(v[j]) + " -> indeks " + to_string(j + 1));
            sleepMs(DELAY);
            --j;
        }

        // Sisipkan key ke posisi yang tepat
        v[j + 1] = key;
        draw(v, -1, j + 1, i + 1, 0, cmp, shifts,
             "Sisipkan key=" + to_string(key) + " di indeks " + to_string(j + 1));
        sleepMs(DELAY);
    }

    draw(v, -1, -1, n, 0, cmp, shifts, "SELESAI - data terurut!");
}

int main()
{
    enableANSI();

    vector<int> v(N);
    for (int i = 0; i < N; ++i)
        v[i] = i + 1;

    mt19937 rng(random_device{}());
    shuffle(v.begin(), v.end(), rng);

    cout << "\x1b[2J"; // bersihkan layar sekali
    insertionSortAnimated(v);

    cout << "\n";
    return 0;
}