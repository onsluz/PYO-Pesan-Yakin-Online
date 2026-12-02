
Mulai

// =========================
// 1. Inisialisasi
// =========================
Tentukan BARIS = 5, KOLOM = 8, MAKS_TIKET = 6
Tentukan BATAS_KUNCI_DETIK = 600, BIAYA_LAYANAN = 3000
Tentukan daftarKota[3] dengan {nama, cabang[2]}
Tentukan daftarFilm[5] dengan {judul, durasi, harga}
Tentukan daftarFnB[5] dengan {nama, harga}
Tentukan daftarJam[4], namaMetode[4]
daftarAkun = muatAkun() dari file "akun.txt"

// =========================
// 2. Registrasi dan login
// =========================
sudahLogin = salah
Selama sudahLogin = salah
    Tampilkan "Sudah punya akun? (1 = Ya, 2 = Belum)"
    Input punya
    Jika punya = 1
        Ulangi sampai registrasi berhasil
            Input nama, email, password
            Jika email sudah terdaftar, ulangi
            otp = acak(1000, 9999)
            Tampilkan otp
            Input kodeOTP
            Jika kodeOTP = otp
                Simpan akun baru ke "akun.txt"
                registrasi berhasil
    Untuk percobaan = 1 sampai 3
        Input email, password
        Jika email dan password cocok dengan akun
            pengguna = akun tersebut
            sudahLogin = benar
            keluar dari perulangan
        Jika tidak
            Tampilkan "Email/password salah"

// =========================
// 3. Pilih kota, cabang, film, tanggal
// =========================
Tampilkan daftarKota, Input kota
Tampilkan cabang kota tersebut, Input cabang
Tampilkan daftarFilm, Input film
Tampilkan 3 pilihan tanggal (hari ini sampai 2 hari berikutnya)
Input tanggal

// =========================
// 4. Pilih jam tayang
// =========================
Buat jadwalAda[4] secara acak, minimal satu jadwal tersedia
Selama jadwal belum tersedia
    Tampilkan daftarJam, tandai yang penuh
    Input jam
    Jika jadwalAda[jam] = salah
        Tampilkan "Jadwal tidak tersedia"

// =========================
// 5. Pilih jumlah tiket dan kursi
// =========================
Input jumlahTiket (1 sampai MAKS_TIKET)
Buat denah terisi[BARIS][KOLOM] secara acak
Untuk n = 1 sampai jumlahTiket
    Selama kursi belum dipilih
        Tampilkan denah kursi
        Input kursi
        Jika format kursi salah
            Tampilkan "Format kursi tidak valid"
        Jika tidak, jika kursi sudah terisi
            Tampilkan "Kursi tidak tersedia"
        Jika tidak
            Tandai kursi terpilih, simpan ke kursiDipilih

// =========================
// 6. Kunci kursi sementara
// =========================
waktuKunci = waktuSekarang
Tampilkan "Kursi dikunci selama 10 menit"

// =========================
// 7. Tambah makanan dan minuman
// =========================
totalFnB = 0
Input tambah (1 = Ya, 2 = Tidak)
Jika tambah = 1
    Tampilkan daftarFnB
    Selama benar
        Input kode (0 selesai)
        Jika kode = 0, keluar dari perulangan
        Input qty
        Simpan {kode, qty} ke pesanFnB
        totalFnB = totalFnB + qty * harga menu

// =========================
// 8. Promo dan total harga
// =========================
hargaTiket = jumlahTiket * harga film
biayaLayanan = jumlahTiket * BIAYA_LAYANAN
subtotal = hargaTiket + totalFnB + biayaLayanan
potongan = 0
Input pakaiPromo (1 = Ya, 2 = Tidak)
Jika pakaiPromo = 1
    Input kode promo
    Jika kode = "HEMAT10"
        potongan = (hargaTiket + totalFnB) * 10%
    Jika tidak, jika kode = "FILM15K"
        potongan = 15000
    Jika tidak
        Tampilkan "Kode promo tidak valid"
    Jika potongan > subtotal
        potongan = subtotal
totalBayar = subtotal - potongan

// =========================
// 9. Ringkasan pesanan
// =========================
Tampilkan pemesan, bioskop, film, jadwal, kursi
Tampilkan tiket, F&B, biaya layanan, promo, totalBayar

// =========================
// 10. Pembayaran
// =========================
lunas = salah, batal = salah
Selama lunas = salah dan batal = salah
    Tampilkan metode pembayaran, Input metode
    Buat refID dari kode metode dan angka acak 4 digit
    Tampilkan metode, refID, nominal totalBayar
    Input hasil (1 = Berhasil, 2 = Gagal/Belum)
    Jika hasil = 1
        lunas = benar
    Jika tidak
        Jika waktuSekarang - waktuKunci >= BATAS_KUNCI_DETIK
            batal = benar
        Jika tidak
            Tampilkan "Pembayaran belum berhasil, pilih metode lagi"

Jika batal = benar
    Tampilkan "Pesanan dibatalkan dan kursi dilepas"
    Selesai

// =========================
// 11. Buat e-ticket dan kode QR
// =========================
nomorPesanan = baca "counter.txt", simpan nomorPesanan + 1
kodeQR = "QR-" + nomorPesanan (4 digit) + "-" + angka acak 4 digit
Susun e-ticket dari data pesanan
Tampilkan e-ticket
Simpan e-ticket ke file "TIKET" + nomorPesanan + ".txt"
Tampilkan "E-ticket dikirim ke email"

// =========================
// 12. Scan QR di gate
// =========================
Tampilkan jadwal, tunggu pengguna menekan Enter
Selama qrValid = salah
    Input scan
    Jika scan = kodeQR
        qrValid = benar
    Jika tidak
        Tampilkan "QR tidak valid, hubungi petugas"

// =========================
// 13. Masuk studio
// =========================
Tampilkan "QR valid, silakan masuk studio dan selamat menonton"

Selesai
