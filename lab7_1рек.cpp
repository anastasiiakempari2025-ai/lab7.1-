// Lab_07_1_rec.cpp
// Кемпа Анастасія
// Лабораторна робота №7.1 (рекурсивний спосіб)
// Варіант 12

#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void Create(int** P, int r, int c, int Low, int High);
void Print(int** P, int r, int c);
void Sort(int** P, int r, int c);
void Change(int** P, int r, int col1, int col2);
void Calc(int** P, int r, int c, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));
    int Low = -21, High = 24;
    int r = 9, c = 6;

    int** P = new int* [r];
    for (int i = 0; i < r; i++)
        P[i] = new int[c];

    Create(P, r, c, Low, High);
    cout << "Initial matrix:\n";
    Print(P, r, c);

    Sort(P, r, c);
    cout << "Sorted matrix:\n";
    Print(P, r, c);

    int S = 0, k = 0;
    Calc(P, r, c, S, k);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    cout << "Modified matrix:\n";
    Print(P, r, c);

    for (int i = 0; i < r; i++)
        delete[] P[i];
    delete[] P;
}

void Create(int** P, int r, int c, int Low, int High)
{
    static int i = 0, j = 0;
    if (i >= r) { i = j = 0; return; }
    P[i][j] = Low + rand() % (High - Low + 1);
    j++;
    if (j == c) { j = 0; i++; }
    Create(P, r, c, Low, High);
}

void Print(int** P, int r, int c)
{
    static int i = 0, j = 0;
    if (i >= r) { i = j = 0; cout << endl; return; }
    cout << setw(5) << P[i][j];
    j++;
    if (j == c) { j = 0; i++; cout << endl; }
    Print(P, r, c);
}

void Change(int** P, int r, int col1, int col2)
{
    static int i = 0;
    if (i >= r) { i = 0; return; }
    int tmp = P[i][col1];
    P[i][col1] = P[i][col2];
    P[i][col2] = tmp;
    i++;
    Change(P, r, col1, col2);
}

void Sort(int** P, int r, int c)
{
    static int j0 = 0, j1 = 0;
    if (j0 >= c - 1) { j0 = j1 = 0; return; }
    if (j1 < c - j0 - 1)
    {
        if ((P[0][j1] < P[0][j1 + 1]) ||
            (P[0][j1] == P[0][j1 + 1] && P[1][j1] < P[1][j1 + 1]) ||
            (P[0][j1] == P[0][j1 + 1] && P[1][j1] == P[1][j1 + 1] && P[2][j1] > P[2][j1 + 1]))
            Change(P, r, j1, j1 + 1);
        j1++;
    }
    else { j1 = 0; j0++; }
    Sort(P, r, c);
}

void Calc(int** P, int r, int c, int& S, int& k)
{
    static int i = 0, j = 0;
    if (i >= r) { i = j = 0; return; }
    if (P[i][j] % 3 == 0 && P[i][j] >= 0)
    {
        S += P[i][j];
        k++;
        P[i][j] = 0;
    }
    j++;
    if (j == c) { j = 0; i++; }
    Calc(P, r, c, S, k);
}
