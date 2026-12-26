# Aplikasi CLI Inventory Toko Bangunan
# Inventory Toko Bangunan CLI 
Aplikasi berbasis konsol (CLI) dalam bahasa C untuk mengelola daftar inventory toko bangunan dengan penyimpanan file teks (`inventory.txt`).
Aplikasi CLI sederhana dalam 1 file ([main.c](main.c)) untuk mengelola inventory toko bangunan dengan penyimpanan file teks ([inventory.txt](inventory.txt)).
## Fitur
- **Navigasi Menu Interaktif**: Sorotan berpindah menggunakan tombol **Panah Atas/Bawah** + **Enter**, atau langsung menekan tombol huruf pintasan di dalam kurung:
  - `(T)ambah Data` — menambah item baru pada salah satu dari 5 kelompok (`Semen`, `Cat`, `Keramik`, `Sanitasi`, `Elektronik`).
  - `(U)bah Data` — mengubah nama, deskripsi, dan/atau harga item yang sudah ada (tekan Enter untuk mempertahankan nilai lama).
  - `(H)apus Data` — menghapus item tertentu dengan konfirmasi.
  - `Tampi(l)kan Data` — menampilkan seluruh item dikelompokkan berdasarkan 5 kategori.
  - `(K)eluar` — keluar dari aplikasi.
- **Penyimpanan File Teks**: Tersimpan otomatis di `inventory.txt` dengan format `Kelompok|Nama|Deskripsi|Harga`.
