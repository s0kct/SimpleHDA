# SimpleHDA 1.0.4-alpha Universal Native

Basis sumber adalah [tag upstream v1.0.4-alpha](https://github.com/laobamac/SimpleHDA/releases/tag/v1.0.4-alpha), commit `0748ca787d049bc75ef1e4ea46701ddc92f552b4`. Paket asli 41 katalog dari fork disertakan.

Mode AppleHDA menerbitkan kunci nama dan `IOAudioDeviceLocalizedBundle` ke bundle Universal Native yang sama dengan versi 1.0.2. CoreAudio memilih bahasa macOS. Mode AppleHDA melewati pemilihan bahasa kernel dan hook selector upstream. Jalur ini berlaku baik dengan konfigurasi AppleALC bawaan maupun AppleALC eksternal. Mode VoodooHDA dan pilihan bahasanya tetap mengikuti upstream. Perilaku deteksi HAL tetap mengikuti upstream.

## Build

```sh
zsh Tools/build.zsh Release Debug
python3 Tools/package.py --channel pre
```

Jika pemeriksaan trust tanda tangan Apple gagal, `SIMPLEHDA_HASH_ONLY=1 zsh Tools/build.zsh Release Debug` memakai verifikasi SHA-256 untuk payload asli dan memeriksa kesamaan salinan HAL. Mode itu melewati verifikasi trust dan hanya menerima payload bawaan.

## Instalasi uji dan rollback

1. Gunakan EFI cadangan yang bisa di-boot. Cadangkan `config.plist` dan `SimpleHDA.kext` 1.0.2.
2. Pertahankan urutan Lilu → AppleALC → SimpleHDA, layout codec yang berfungsi, serta `DisableLinkeditJettison`. Ganti hanya `SimpleHDA.kext` di EFI cadangan. Untuk uji AppleHDA, gunakan konfigurasi tanpa `-shdavd`.
3. Pertahankan paket lokalisasi dan konfigurasi HAL yang sudah bekerja. Instal `SimpleHDA-Localization.pkg` dari arsip jika bundle belum tersedia. HAL bersifat opsional.
4. Boot EFI cadangan. Cek bahwa versi 1.0.4 aktif, nama perangkat mengikuti bahasa macOS, dan speaker, mikrofon, serta headphone berfungsi. Uji tanpa dan dengan HAL jika ingin membandingkan kedua jalur.
5. Untuk rollback, boot EFI lama atau pulihkan kext dan konfigurasi EFI yang dicadangkan. Paket bahasa yang sudah terpasang dapat dipakai kembali dengan 1.0.2.

```sh
kmutil showloaded | grep -Ei 'Lilu|AppleALC|SimpleHDA'
ioreg -lw0 | grep -E 'SimpleHDA(State|Detail|LocalizationMode|HALMode)|IOAudioDeviceLocalizedBundle'
```

Uji boot alpha di Tahoe lulus pada mesin pengguna. UUID kext yang dimuat sama dengan build Release. Sistem melaporkan backend AppleHDA native, AppleALC eksternal 1.9.9, mode `native-bundle-keys`, dan pengalihan HAL aktif. Pengguna mengonfirmasi audio dan pelokalan berfungsi seperti pada 1.0.2. GoldenGate dan backend alternatif belum tercakup dalam uji ini.
