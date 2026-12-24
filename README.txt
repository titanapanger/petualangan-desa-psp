PETUALANGAN DESA — PROTOTIPE PSP

Isi:
- main.c: prototipe 3D sederhana (tanah, rumah, karakter berbentuk balok)
- Makefile: konfigurasi build PSPSDK
- .github/workflows/build.yml: build otomatis melalui GitHub Actions

Kontrol prototipe:
- D-pad kiri/kanan: gerak kiri/kanan
- D-pad atas/bawah: gerak maju/mundur

Cara build:
1. Buat repository GitHub baru bernama petualangan-desa-psp.
2. Upload seluruh isi folder proyek ini ke repository (termasuk folder .github).
3. Buka tab Actions dan jalankan workflow "Build Petualangan Desa PSP".
4. Jika build berhasil, unduh artifact "Petualangan-Desa-PSP".
5. Ekstrak di Android, lalu buka EBOOT.PBP dari PPSSPP melalui menu Games.

Catatan:
Ini adalah prototipe awal untuk menguji pipeline kompilasi dan scene 3D.
Model karakter, animasi, pepohonan, sawah, dialog, dan misi akan ditambahkan bertahap.
Build memakai image PSPDEV yang disediakan komunitas PSPDEV.
