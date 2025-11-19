/*
 * Nama File: numerical_integration.cpp
 * Deskripsi: Implementasi metode integrasi numerik (Trapezoidal, Romberg, Gauss Quadrature)
 * Referensi: Lec1_Numerical Integration.pdf
 */

#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
#include <functional>

using namespace std;

// ==========================================
// 1. Definisi Fungsi yang akan diintegralkan
// ==========================================
// Contoh fungsi f(x) = x^2 sesuai contoh di slide 
// fungsi bisa diubah sesuai kebutuhan, misal f(x) = sin(x)
double func(double x) {
    return x * x; // Ubah fungsi sesuai kebutuhan
}

// ==========================================
// 2. Metode Trapezoida (Multiple Application)
// ==========================================
// Referensi Slide 24 
// Rumus: I ~ h/2 * [f(x0) + 2*sum(fi) + f(xn)]
double trapezoidalRule(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = func(a) + func(b);
    
    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        sum += 2 * func(x);
    }
    
    return (h / 2) * sum;
}

// ==========================================
// 3. Metode Integrasi Romberg
// ==========================================
// Referensi Slide 43
// Menggunakan ekstrapolasi Richardson untuk meningkatkan akurasi
void rombergIntegration(double a, double b, int n) {
    vector<vector<double>> R(n + 1, vector<double>(n + 1));
    
    cout << "\n--- Hasil Integrasi Romberg ---" << endl;
    
    // R(0,0) -> Inisialisasi awal
    double h = b - a;
    R[0][0] = (h / 2) * (func(a) + func(b));
    
    cout << fixed << setprecision(6);
    cout << "R(0,0) = " << R[0][0] << endl;

    // Loop untuk baris (n)
    for (int i = 1; i <= n; i++) {
        h /= 2.0;
        
        // Menghitung Sum untuk Recursive Trapezoid
        double sum = 0.0;
        for (int k = 1; k <= pow(2, i - 1); k++) {
            sum += func(a + (2 * k - 1) * h);
        }
        
        // Rumus Rekursif Trapezoida: R(i,0)
        R[i][0] = 0.5 * R[i-1][0] + h * sum;
        
        // Ekstrapolasi Richardson: R(n,m) 
        // Rumus: R(n,m) = (4^m * R(n,m-1) - R(n-1,m-1)) / (4^m - 1)
        for (int j = 1; j <= i; j++) {
            double factor = pow(4, j);
            R[i][j] = (factor * R[i][j-1] - R[i-1][j-1]) / (factor - 1);
        }
    }

    // Menampilkan Tabel Romberg
    cout << "\nTabel Romberg:" << endl;
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= i; j++) {
            cout << R[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "Hasil Akhir Romberg: " << R[n][n] << endl;
}

// ==========================================
// 4. Metode Gauss Quadrature (3 Titik)
// ==========================================
// Referensi Slide 52-53 
// Menggunakan bobot (c) dan node (x) yang sudah ditentukan untuk n=3
// Transformasi integral dari [a,b] ke [-1,1] diperlukan
double gaussQuadrature3Point(double a, double b) {
    // Data untuk 3 titik (Gaussian Legendre)
    // x (nodes) dan c (weights) standar untuk interval [-1, 1]
    double x_nodes[] = {-0.774596669, 0.0, 0.774596669}; // akar dari 3/5
    double c_weights[] = {0.555555556, 0.888888889, 0.555555556}; // 5/9, 8/9, 5/9
    
    double sum = 0.0;
    
    // Transformasi variabel dari t di [-1,1] ke x di [a,b]
    // x = ((b-a)*t + (b+a))/2
    // dx = ((b-a)/2) dt
    
    double factor_1 = (b - a) / 2.0;
    double factor_2 = (b + a) / 2.0;
    
    for (int i = 0; i < 3; i++) {
        double x_real = factor_1 * x_nodes[i] + factor_2;
        sum += c_weights[i] * func(x_real);
    }
    
    return factor_1 * sum;
}

// ==========================================
// Main Program
// ==========================================
int main() {
    double a, b;
    int n_trap, n_romb;

    cout << "=== Program Integrasi Numerik C++ ===" << endl;
    cout << "Fungsi yang diuji: f(x) = x^2" << endl; // Sesuaikan dengan fungsi di atas
    
    // Input batas integrasi
    cout << "Masukkan batas bawah (a): "; cin >> a;
    cout << "Masukkan batas atas (b): "; cin >> b;
    
    // 1. Eksekusi Trapezoida
    cout << "\n--- Metode Trapezoida ---" << endl;
    cout << "Masukkan jumlah segmen (n): "; cin >> n_trap;
    double resTrap = trapezoidalRule(a, b, n_trap);
    cout << "Hasil Trapezoida: " << resTrap << endl;

    // 2. Eksekusi Romberg
    cout << "\nMasukkan orde maksimum Romberg (misal 3 atau 4): "; cin >> n_romb;
    rombergIntegration(a, b, n_romb);

    // 3. Eksekusi Gauss Quadrature
    cout << "\n--- Metode Gauss Quadrature (3 Titik) ---" << endl;
    double resGauss = gaussQuadrature3Point(a, b);
    cout << "Hasil Gauss Quadrature: " << resGauss << endl;
    
    // Perbandingan dengan Solusi Analitik (Eksak) untuk x^2
    // Integral x^2 adalah x^3/3
    double exact = (pow(b, 3) / 3.0) - (pow(a, 3) / 3.0);
    cout << "\n--- Evaluasi Error ---" << endl;
    cout << "Nilai Eksak (Analitik): " << exact << endl;
    cout << "Error Trapezoida: " << abs(exact - resTrap) << endl;
    cout << "Error Gauss Quad: " << abs(exact - resGauss) << endl;

    return 0;
}