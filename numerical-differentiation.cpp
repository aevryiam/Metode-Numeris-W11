/*
 * Nama File: numerical_differentiation.cpp
 * Deskripsi: Implementasi metode diferensiasi numerik (Forward, Backward, Central, Richardson)
 * Referensi: Lec1_1_Numerical Differentiation.pdf
 */

#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
#include <functional>

using namespace std;

// ==========================================
// 1. Definisi Fungsi yang akan diturunkan
// ==========================================

// Contoh 1: Polinomial dari Slide 11
// f(x) = -0.1x^4 - 0.15x^3 - 0.5x^2 - 0.25x + 1.2
double func1(double x) {
    return -0.1 * pow(x, 4) - 0.15 * pow(x, 3) - 0.5 * pow(x, 2) - 0.25 * x + 1.2;
}

// Turunan eksak f'(x) untuk perhitungan error (Slide 11)
double func1_derivative_exact(double x) {
    return -0.4 * pow(x, 3) - 0.45 * pow(x, 2) - 1.0 * x - 0.25;
}

// Contoh 2: Fungsi Trigonometri dari Slide 21
// f(x) = x^cos(x)
double func2(double x) {
    return pow(x, cos(x));
}

// ==========================================
// 2. Metode Diferensiasi Dasar (Slide 4)
// ==========================================

double forwardDifference(function<double(double)> f, double x, double h) {
    return (f(x + h) - f(x)) / h;
}

double backwardDifference(function<double(double)> f, double x, double h) {
    return (f(x) - f(x - h)) / h;
}

double centralDifference(function<double(double)> f, double x, double h) {
    return (f(x + h) - f(x - h)) / (2 * h);
}

// ==========================================
// 3. Ekstrapolasi Richardson (Slide 20)
// ==========================================
// D(n,m) = (4^m * D(n, m-1) - D(n-1, m-1)) / (4^m - 1)
void richardsonExtrapolation(function<double(double)> f, double x, double h, int n_levels) {
    vector<vector<double>> D(n_levels, vector<double>(n_levels));

    cout << "\n--- Tabel Ekstrapolasi Richardson ---" << endl;
    cout << "h awal = " << h << " pada x = " << x << endl;

    // Kolom Pertama: Central Difference dengan step h, h/2, h/4, ...
    // D(n,0) = Phi(h / 2^n)
    double current_h = h;
    for (int i = 0; i < n_levels; i++) {
        D[i][0] = centralDifference(f, x, current_h);
        current_h /= 2.0;
    }

    // Menghitung kolom selanjutnya menggunakan rumus rekursif
    for (int m = 1; m < n_levels; m++) {
        for (int i = m; i < n_levels; i++) {
            double factor = pow(4, m);
            D[i][m] = (factor * D[i][m - 1] - D[i - 1][m - 1]) / (factor - 1);
        }
    }

    // Menampilkan Tabel
    cout << fixed << setprecision(6);
    for (int i = 0; i < n_levels; i++) {
        for (int j = 0; j <= i; j++) {
            cout << D[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "Estimasi Terbaik: " << D[n_levels - 1][n_levels - 1] << endl;
}

// ==========================================
// Main Program
// ==========================================
int main() {
    cout << "=== IMPLEMENTASI METODE DIFERENSIASI NUMERIK ===\n" << endl;

    // --- BAGIAN 1: Perbandingan Metode Dasar ---
    // Menggunakan Contoh Slide 11: f(x) pada x = 0.5
    double x1 = 0.5;
    double h1_a = 0.5;
    double h1_b = 0.25;
    double exact_val = func1_derivative_exact(x1);

    cout << "Kasus 1: f(x) = -0.1x^4 - 0.15x^3 - 0.5x^2 - 0.25x + 1.2" << endl;
    cout << "Titik x = " << x1 << ", Nilai Eksak f'(0.5) = " << exact_val << "\n" << endl;

    auto print_result = [&](string method, double val) {
        double error = abs((exact_val - val) / exact_val) * 100.0;
        cout << left << setw(20) << method 
             << " | Hasil: " << setw(10) << val 
             << " | Error: " << error << "%" << endl;
    };

    cout << "A. Step size h = " << h1_a << endl;
    print_result("Forward Diff", forwardDifference(func1, x1, h1_a));
    print_result("Backward Diff", backwardDifference(func1, x1, h1_a));
    print_result("Central Diff", centralDifference(func1, x1, h1_a));
    
    cout << "\nB. Step size h = " << h1_b << endl;
    print_result("Forward Diff", forwardDifference(func1, x1, h1_b));
    print_result("Backward Diff", backwardDifference(func1, x1, h1_b));
    print_result("Central Diff", centralDifference(func1, x1, h1_b));

    // --- BAGIAN 2: Ekstrapolasi Richardson ---
    // Menggunakan Contoh Slide 21: f(x) = x^cos(x) pada x = 0.6, h = 0.1
    cout << "\n\nKasus 2: Ekstrapolasi Richardson untuk f(x) = x^cos(x)" << endl;
    double x2 = 0.6;
    double h2 = 0.1; // h awal
    int levels = 3;  // Menghitung sampai D(2,2) sesuai slide 23

    richardsonExtrapolation(func2, x2, h2, levels);

    return 0;
}