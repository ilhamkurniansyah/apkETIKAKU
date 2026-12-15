# EtikaKu

Aplikasi desktop Windows untuk belajar etika sehari-hari, dibangun dengan Qt 6 Widgets (C++20).

EtikaKu berisi 24 materi, kuis, 12 simulasi situasi, dan 30 tantangan harian. Progres seperti poin, streak, materi selesai, dan tantangan tersimpan secara lokal memakai `QSettings`.

## Fitur

- 14 layar: beranda, masuk, daftar, dasbor, materi + detail, kuis + hasil, simulasi + detail + hasil, tantangan, poin, leaderboard, profil
- Filter kategori dan pencarian pada katalog materi
- Kuis dinilai otomatis dengan ringkasan jawaban
- Simulasi dengan tiga pilihan sikap dan konsekuensi masing-masing
- Tantangan harian yang bisa ditandai selesai, dengan poin dan streak
- Font Atkinson Hyperlegible Next yang dibundel, 33 ikon vektor gambar sendiri
- Mode `--selftest` dan `--capture` untuk verifikasi

## Build

Dibutuhkan CMake 3.21+, Qt 6 (Widgets), dan compiler C++20.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Executable ada di `build/etikaku.exe`. Untuk menjalankan di mesin tanpa Qt, salin DLL Qt ke folder yang sama (lihat folder `dist/`).

## Verifikasi

```bash
etikaku.exe --selftest
etikaku.exe --capture <folder-output>
```

`--selftest` menjalankan serangkaian pemeriksaan interaktif dan harus berakhir dengan `ALL CHECKS PASSED`.

## Struktur

- `src/` — kode aplikasi (halaman, widget, state, data)
- `resources/fonts/` — font yang dibundel
- `tools/` — skrip pembantu untuk aset font
