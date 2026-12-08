#include <iostream> // Library standar untuk input (cin) dan output (cout)
#include <vector>   // Library untuk menggunakan struktur data array dinamis (vector)
#include <string>   // Library untuk mengelola tipe data teks (string)
using namespace std; // Agar tidak perlu menulis 'std::' di depan cout, cin, atau vector

// =========================================================================
// FUNGSI 1: BINARY SEARCH MODIFIKASI (Mencari batas indeks awal atau akhir)
// Parameter:
// - daftarSKU   : list kode produk di gudang (menggunakan '&' agar hemat memori)
// - targetSKU   : kode barang yang sedang dicari user
// - cariPertama : penentu arah (true = cari paling kiri/awal, false = paling kanan/akhir)
// =========================================================================
int cariBatasProduk(const vector<int>& daftarSKU, int targetSKU, bool cariPertama) {
    int kiri = 0;                       // Penunjuk batas awal pencarian (indeks ke-0)
    int kanan = daftarSKU.size() - 1;   // Penunjuk batas akhir pencarian (indeks terakhir)
    int indeksDitemukan = -1;           // Menyimpan posisi ditemukan (-1 artinya belum/tidak ketemu)

    // Perulangan terus berjalan selama area pencarian masih valid (kiri tidak melewati kanan)
    while (kiri <= kanan) {
        // Menghitung titik tengah list (rumus ini mencegah error overflow jika data jutaan)
        int tengah = kiri + (kanan - kiri) / 2;

        // KONDISI 1: Data di titik tengah SAMA dengan kode SKU yang dicari
        if (daftarSKU[tengah] == targetSKU) {
            indeksDitemukan = tengah; // Catat sementara posisi indeks ini
            
            // Kunci modifikasi Binary Search: pencarian TIDAK langsung berhenti di sini!
            if (cariPertama) {
                // Jika sedang mencari kemunculan PERTAMA, geser batas kanan ke kiri
                // untuk mengecek apakah masih ada barang dengan SKU sama di sebelah kirinya
                kanan = tengah - 1;
            } else {
                // Jika sedang mencari kemunculan TERAKHIR, geser batas kiri ke kanan
                // untuk mengecek apakah masih ada barang dengan SKU sama di sebelah kanannya
                kiri = tengah + 1;
            }
        } 
        // KONDISI 2: Data di titik tengah LEBIH KECIL dari target
        else if (daftarSKU[tengah] < targetSKU) {
            // Karena list sudah terurut, target pasti ada di belahan kanan
            kiri = tengah + 1; // Buang bagian kiri, fokus cari di sebelah kanan
        } 
        // KONDISI 3: Data di titik tengah LEBIH BESAR dari target
        else {
            // Target pasti ada di belahan kiri
            kanan = tengah - 1; // Buang bagian kanan, fokus cari di sebelah kiri
        }
    }

    // Mengembalikan indeks paling pinggir yang berhasil ditemukan (atau -1 jika tidak ada)
    return indeksDitemukan;
}

// =========================================================================
// FUNGSI 2: MENGHITUNG TOTAL STOK BARANG
// Menggabungkan hasil pencarian batas awal dan batas akhir
// =========================================================================
int hitungStokProduk(const vector<int>& daftarSKU, int targetSKU) {
    // Langkah 1: Cari indeks kemunculan pertama (parameter ketiga = true)
    int posisiAwal = cariBatasProduk(daftarSKU, targetSKU, true);

    // Validasi: Jika posisiAwal bernilai -1, artinya barang tersebut memang kosong/tidak ada
    if (posisiAwal == -1) {
        return 0; // Langsung kembalikan stok 0 tanpa perlu mencari batas akhir
    }

    // Langkah 2: Cari indeks kemunculan terakhir (parameter ketiga = false)
    int posisiAkhir = cariBatasProduk(daftarSKU, targetSKU, false);

    // Langkah 3: Hitung selisih indeks lalu ditambah 1 untuk mendapatkan jumlah unit
    // Contoh: ketemu di indeks 2 sampai indeks 5 -> (5 - 2) + 1 = 4 unit
    return (posisiAkhir - posisiAwal) + 1;
}

// =========================================================================
// FUNGSI 3: KONVERSI KODE SKU KE NAMA PRODUK
// Hanya untuk memperjelas tampilan output agar lebih manusiawi/realistis
// =========================================================================
string dapatkanNamaProduk(int sku) {
    if (sku == 101) return "Indomie Goreng";
    if (sku == 105) return "Kopi Susu";
    if (sku == 112) return "Teh Botol";
    if (sku == 120) return "Air Mineral";
    return "Produk Tidak Terdaftar"; // Jika user memasukkan kode di luar daftar
}

// =========================================================================
// FUNGSI 4: ANTARMUKA INTERAKSI PENGGUNA (MENU & INPUT)
// =========================================================================
void menuPencarianStok(const vector<int>& rakGudangSKU) {
    int skuDicari; // Variabel untuk menampung angka inputan user

    // Menampilkan daftar opsi yang tersedia di gudang
    cout << "=== SISTEM CEK STOK GUDANG ===" << endl;
    cout << "Daftar Produk yang Tersedia di Sistem:" << endl;
    cout << "  [101] Indomie Goreng" << endl;
    cout << "  [105] Kopi Susu" << endl;
    cout << "  [112] Teh Botol" << endl;
    cout << "  [120] Air Mineral" << endl;
    cout << "------------------------------" << endl;
    
    // Meminta user mengetikkan salah satu kode SKU
    cout << "Masukkan kode SKU yang ingin dicek: ";
    cin >> skuDicari; // Membaca input dari keyboard

    // Memanggil fungsi-fungsi pemroses data
    string namaProduk = dapatkanNamaProduk(skuDicari);
    int totalStok = hitungStokProduk(rakGudangSKU, skuDicari);

    // Menampilkan hasil akhir ke layar
    cout << "\n--- HASIL PENCARIAN ---" << endl;
    cout << "Nama Produk : " << namaProduk << " (SKU: " << skuDicari << ")" << endl;
    cout << "Sisa Stok   : " << totalStok << " unit" << endl;
}

// =========================================================================
// FUNGSI UTAMA (MAIN) - Titik awal program dieksekusi
// =========================================================================
int main() {
    // Membuat list kosong untuk menampung data fisik barang di rak gudang
    vector<int> rakGudangSKU;

    // Mengisi data ke dalam vector menggunakan push_back 
    // SYARAT MUTLAK BINARY SEARCH: Data wajib dimasukkan secara terurut (ascending)
    rakGudangSKU.push_back(101); // Indeks 0 -> Indomie Goreng (unit 1)
    rakGudangSKU.push_back(101); // Indeks 1 -> Indomie Goreng (unit 2)
    rakGudangSKU.push_back(105); // Indeks 2 -> Kopi Susu (unit 1)
    rakGudangSKU.push_back(105); // Indeks 3 -> Kopi Susu (unit 2)
    rakGudangSKU.push_back(105); // Indeks 4 -> Kopi Susu (unit 3)
    rakGudangSKU.push_back(105); // Indeks 5 -> Kopi Susu (unit 4)
    rakGudangSKU.push_back(112); // Indeks 6 -> Teh Botol (unit 1)
    rakGudangSKU.push_back(112); // Indeks 7 -> Teh Botol (unit 2)
    rakGudangSKU.push_back(120); // Indeks 8 -> Air Mineral (unit 1)

    // Menjalankan fungsi menu utama dengan mengirimkan data rakGudangSKU
    menuPencarianStok(rakGudangSKU);

    return 0; // Menandakan program selesai dijalankan tanpa error
}
