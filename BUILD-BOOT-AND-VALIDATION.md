# SimpleHDA 1.0.2 Universal Native

Kandidat ini menggabungkan fork s0kct/SimpleHDA pada `7e0977d` dan [rilis upstream v1.0.2](https://github.com/laobamac/SimpleHDA/releases/tag/v1.0.2) pada `3596c76ecbfa3a8e786d9eb7fb22ca32f4c0d7a1`. Lilu, AppleALC, dan SimpleHDA tetap berupa tiga kext terpisah. Mekanisme pemuatan AppleHDA dan pustaka DSP GoldenGate mengikuti upstream 1.0.2.

Integrasi membungkus dua setter nama perangkat yang digunakan payload AppleHDA. Setter memublikasikan `IOAudioDeviceLocalizedBundle` dan memperluas `DeviceN` serta `DeviceS` ke kunci lengkap. Penulisan properti bundle yang berasal dari payload juga diarahkan ke `../../../Library/Audio/Plug-Ins/SimpleHDA/SimpleHDALocalization.bundle`. Jalur ini relatif terhadap `/System/Library/Extensions`. Nilai lain diteruskan dan pengalihan HAL tetap mengikuti deteksi upstream. Pemilihan bahasa menjadi tanggung jawab CoreAudio. Port ini menghapus pemilihan bahasa di kernel dan rute global selector. Lingkup yang dituju adalah nama perangkat.

## Build

Dari direktori sumber, gunakan Xcode lengkap, Git, dan Python 3.

```sh
zsh Tools/build.zsh Release Debug
python3 Tools/prepare_localization.py
python3 Tools/package.py
```

Build driver berada di `Build/Release` dan `Build/Debug`. Perintah terakhir membuat arsip di `Dist` dan menyertakan paket pelokalan asli dari fork. Paket yang dibuat ulang oleh `prepare_localization.py` berada di `Build/SimpleHDA-Localization.pkg`.

Jika pemeriksaan tanda tangan payload bawaan gagal pada host dengan `CSSMERR_TP_NOT_TRUSTED`, build lokal ini dapat direproduksi dengan `SIMPLEHDA_HASH_ONLY=1 zsh Tools/build.zsh Release Debug`. Mode eksplisit ini memeriksa inventaris dan SHA-256 payload AppleHDA dan DSP, serta membandingkan berkas HAL salinan dengan aslinya. Mode ini melewati pemeriksaan trust tanda tangan dan hanya menerima payload bawaan.

## Uji pada EFI cadangan

1. Cadangkan seluruh EFI yang berfungsi, termasuk `config.plist`, dan siapkan USB EFI yang dapat dipakai untuk boot dan pemulihan.
2. Periksa `pkgutil --pkg-info cn.laobamac.SimpleHDA.Localization` serta keberadaan `/Library/Audio/Plug-Ins/SimpleHDA/SimpleHDALocalization.bundle`. Jika bundle asli sudah lengkap, gunakan instalasi tersebut. Jika belum, pasang paket pelokalan pada macOS target dengan `sudo installer -pkg ./SimpleHDA-Localization.pkg -target /`. Pertahankan konfigurasi HAL yang sekarang berfungsi.
3. Pada EFI uji, ganti `EFI/OC/Kexts/SimpleHDA.kext` dengan build Release. Pertahankan urutan `Lilu → AppleALC → SimpleHDA`, Lilu minimal 1.7.1, layout codec yang berfungsi, dan `Kernel → Quirks → DisableLinkeditJettison` bernilai `true`. Jika entri perlu dibuat, gunakan `OpenCore-Kernel-Add.plist` dari arsip. Untuk EFI khusus Tahoe, batas `25.0.0` hingga `25.99.99` dapat dipertahankan. Jalankan `ocvalidate` dari versi OpenCore yang digunakan terhadap konfigurasi EFI uji.
4. Pengaturan bahasa berasal dari Bahasa & Wilayah macOS. `shda-lang` dapat dihapus dari EFI uji jika sebelumnya ada. Pertahankan nilai NVRAM lain, termasuk `prev-lang:kbd`, serta pengaturan keamanan yang sudah berfungsi.
5. Boot dari USB EFI dan lakukan pemeriksaan berikut.

```sh
kmutil showloaded | grep -Ei 'Lilu|AppleALC|SimpleHDA'
ioreg -lw0 | grep -E 'SimpleHDA(State|Detail|LocalizationMode)|IOAudioDeviceLocalizedBundle|IOAudioDevice(Short)?Name'
system_profiler SPAudioDataType
```

Cari mode `native-bundle-keys` dan properti bundle pada perangkat audio yang relevan. Periksa nama di Bunyi dan Audio MIDI Setup dengan bahasa Jerman dan satu bahasa lain setelah keluar dan masuk kembali atau reboot. Uji speaker, headphone, mikrofon, HDMI/DP jika tersedia, serta sleep/wake. Jika UI menampilkan kunci mentah meski properti bundle benar, penerimaan path atau pencarian kunci di CoreAudio masih perlu ditelusuri.

## Rollback

Boot dari EFI lama atau media cadangan, pulihkan `SimpleHDA.kext` awal beserta `config.plist` cadangan jika diubah, lalu reboot. Bundle bahasa dapat tetap terpasang. Jika paket baru dipasang khusus untuk uji ini dan ingin dibuang, hapus hanya `/Library/Audio/Plug-Ins/SimpleHDA/SimpleHDALocalization.bundle` lalu jalankan `sudo pkgutil --forget cn.laobamac.SimpleHDA.Localization`. Pertahankan bundle `AppleHDAHALPlugIn.bundle` yang digunakan konfigurasi audio lama.

## Batas validasi

Uji pengguna pada macOS Tahoe 26.7.3 mengonfirmasi bahwa SimpleHDA 1.0.2 berhasil dimuat bersama Lilu 1.7.3 dan AppleALC 1.9.9. Nama perangkat tampil dalam bahasa Jerman di menu Bunyi dan Informasi Sistem. Speaker, mikrofon, dan headphone berfungsi dengan maupun tanpa HAL.pkg. GoldenGate, bahasa kedua, HDMI/DP, dan sleep/wake belum tercakup dalam hasil uji ini.

Build Release dan Debug lulus verifikasi Mach-O x86_64, metadata kext dan keberadaan kedua pustaka DSP tertanam. Bundle dari paket asli fork, bundle hasil build ulang, dan bundle yang sudah terpasang pada host memiliki berkas identik. Ketiganya lulus pencarian kunci `DeviceName` pada seluruh 41 katalog melalui NSBundle. Arsip RELEASE resmi upstream cocok dengan SHA-256 metadata GitHub.
