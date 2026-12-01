Mulai

// =========================
// 1. Inisialisasi
// =========================
Tentukan BARIS = 5, KOLOM = 8, MAKS_TIKET = 6
Tentukan BATAS_KUNCI_DETIK = 600      // kursi dikunci ±10 menit
Tentukan BIAYA_LAYANAN = 3000         // per tiket
Tentukan daftarKota[3] dengan {nama, cabang[2]}
Tentukan daftarFilm[5] dengan {judul, durasi, harga}
Tentukan daftarFnB[5] dengan {nama, harga}
Tentukan daftarJam[4] = {"12:00", "14:30", "17:00", "19:30"}
Tentukan namaMetode[4] = {"E-Wallet", "Virtual Account (VA)", "Kartu Kredit/Debit", "QRIS"}
Tentukan daftarAkun[] dengan {nama, email, password}
Tentukan kursiDipilih[]
Tentukan pesanFnB[] dengan {idx, jumlah}
Acak seed random berdasarkan waktu sekarang

// =========================
// 2. Fungsi bantu (input & format)
// =========================
Fungsi formatRupiah(nilai)
    Format nilai dengan titik per 3 digit dari belakang
    Kembalikan "Rp " + hasil + ",00"

Fungsi bacaTeks(prompt)
    Ulangi
        Tampilkan prompt
        Input s
    Selama s kosong
    Kembalikan s

Fungsi bacaAngka(prompt, minimum, maksimum)
    Selama true
        s = bacaTeks(prompt)
        Jika semua karakter s adalah digit dan panjang s < 9
            n = ubahKeAngka(s)
            Jika n >= minimum dan n <= maksimum
                Kembalikan n
        Tampilkan "Input tidak valid! Masukkan angka minimum-maksimum"

Fungsi keHurufBesar(s)
    Ubah setiap karakter s menjadi huruf besar
    Kembalikan s

Fungsi formatTanggal(waktu)
    Kembalikan waktu dengan format "dd-mm-yyyy"

Fungsi angkaEmpatDigit(n)
    Kembalikan n dengan lebar 4 digit, diisi angka 0 di depan

// =========================
// 3. Fungsi akun (file akun.txt, format: email;password;nama)
// =========================
Fungsi muatAkun()
    daftar = kosong
    Jika file "akun.txt" ada
        Untuk setiap baris di file
            Pisahkan baris dengan ';' menjadi email, password, nama
            Jika format salah, lewati baris
            Tambahkan akun ke daftar
    Jika daftar kosong
        Tambahkan akun demo {"Pengguna Demo", "demo@mail.com", "123456"}
    Kembalikan daftar

Fungsi simpanAkun(daftar)
    Buka file "akun.txt" untuk ditulis
    Untuk setiap akun di daftar
        Tulis email;password;nama

Fungsi registrasi(daftar)
    Tampilkan "--- REGISTRASI ---"
    Input nama, email, password
    Jika nama/email/password mengandung ';'
        Tampilkan "Karakter ';' tidak boleh dipakai"
        Kembalikan false
    Untuk setiap akun di daftar
        Jika email sama
            Tampilkan "Email sudah terdaftar"
            Kembalikan false
    otp = random(1000, 9999)
    Tampilkan "[SMS] Kode OTP Anda: " + otp
    Input masukan OTP
    Jika masukan != otp
        Tampilkan "OTP salah! Registrasi gagal"
        Kembalikan false
    Tambahkan akun baru ke daftar
    simpanAkun(daftar)
    Tampilkan "Registrasi berhasil. Silakan login."
    Kembalikan true

Fungsi login(daftar, pengguna)
    Tampilkan "--- LOGIN ---"
    Untuk coba = 1 sampai 3
        Input email, password
        Untuk setiap akun di daftar
            Jika email dan password cocok
                pengguna = akun
                Tampilkan "Login berhasil. Halo, " + nama
                Kembalikan true
        Tampilkan "Email/password salah (coba/3)"
    Kembalikan false

// =========================
// 4. Fungsi denah kursi & nomor pesanan
// =========================
Fungsi tampilDenah(terisi)
    Tampilkan "[ LAYAR ]" dan nomor kolom 1-8
    Untuk setiap baris A-E
        Untuk setiap kolom 1-8
            Jika terisi, tampilkan 'X'
            Jika tidak, tampilkan '.'
    Tampilkan keterangan (. = kosong, X = terisi/dipilih)

Fungsi parseKursi(teks, baris, kolom)
    teks = keHurufBesar(teks)
    Jika panjang teks < 2, kembalikan false
    baris = huruf pertama - 'A'
    kolom = angka dari sisa teks - 1
    Kembalikan true jika baris dan kolom berada dalam rentang denah

Fungsi ambilNomorPesanan()
    Jika file "counter.txt" ada
        Baca nomor
    Jika tidak ada
        nomor = 1
    Jika nomor < 1
        nomor = 1
    Buka file "counter.txt" tulis nomor+1
    Kembalikan nomor

// =========================
// 5. Registrasi / Login
// =========================
Tampilkan judul "PYO"
daftarAkun = muatAkun()
sudahLogin = false
Selama belum sudahLogin
    Tampilkan "Sudah punya akun? (1 = Ya, 2 = Belum)"
    Input punya (1-2)
    Jika punya = 2
        berhasil = false
        Selama belum berhasil
            berhasil = registrasi(daftarAkun)    // gagal -> ulangi
    sudahLogin = login(daftarAkun, pengguna)

// =========================
// 6. Pilih kota, cabang, film, tanggal
// =========================
Tampilkan daftar kota
Input kota (1-3)

Tampilkan daftar cabang dari kota yang dipilih
Input cabang (1-2)
namaCabang = daftarKota[kota].cabang[cabang]

Tampilkan daftar film: judul, durasi, harga
Input film (1-5)

Tampilkan 3 pilihan tanggal (hari ini, +1 hari, +2 hari)
Input pilihan tanggal (1-3)
tanggal = tanggal yang dipilih

// =========================
// 7. Pilih jam tayang
// =========================
Untuk setiap jam di daftarJam
    jadwalAda[i] = simulasi ketersediaan (acak)
Pastikan minimal 1 jadwal tersedia

tersedia = false
Selama belum tersedia
    Tampilkan daftar jam (beri tanda "(PENUH)" jika jadwal tidak ada)
    Input jam (1-4)
    tersedia = jadwalAda[jam]
    Jika belum tersedia
        Tampilkan "Jadwal tidak tersedia, silakan pilih jam lain"

// =========================
// 8. Pilih jumlah tiket & kursi di denah
// =========================
Tampilkan "Pilih jumlah tiket (1-6): "
Input jumlahTiket (1-MAKS_TIKET)

Untuk setiap kursi di denah
    terisi[b][k] = simulasi kursi terisi (acak)

Untuk n = 1 sampai jumlahTiket
    kursiAda = false
    Selama belum kursiAda
        tampilDenah(terisi)
        Input masukan kursi (contoh A5)
        Jika parseKursi(masukan) = false
            Tampilkan "Format kursi tidak valid"
        Jika tidak, jika terisi[b][k] = true
            Tampilkan "Kursi tidak tersedia, silakan pilih kursi lain"
        Jika tidak
            terisi[b][k] = true         // tandai terpilih
            Simpan keHurufBesar(masukan) ke kursiDipilih
            kursiAda = true

// =========================
// 9. Kunci kursi sementara
// =========================
waktuKunci = waktuSekarang
Tampilkan "Kursi dikunci sementara selama 10 menit"

// =========================
// 10. Tambah F&B (opsional)
// =========================
totalFnB = 0
Tampilkan "Tambah F&B? (1 = Ya, 2 = Tidak)"
Input tambah
Jika tambah = 1
    Tampilkan menu makanan & minuman (kode, nama, harga)
    Selama true
        Tampilkan "Masukkan kode menu (0 selesai): "
        Input kode (0-5)
        Jika kode = 0, keluar loop
        Tampilkan "Masukkan jumlah: "
        Input qty (1-20)
        Simpan {kode-1, qty} ke pesanFnB
        totalFnB += qty * daftarFnB[kode-1].harga

// =========================
// 11. Gunakan promo/voucher (opsional)
// =========================
hargaTiket   = jumlahTiket * daftarFilm[film].harga
biayaLayanan = jumlahTiket * BIAYA_LAYANAN
subtotal     = hargaTiket + totalFnB + biayaLayanan
potongan     = 0
kodePromo    = "-"

Tampilkan "Gunakan promo/voucher? (1 = Ya, 2 = Tidak)"
Input pakaiPromo
Jika pakaiPromo = 1
    Input kode promo
    kode = keHurufBesar(kode)
    Jika kode = "HEMAT10"
        potongan = (hargaTiket + totalFnB) * 10%
        kodePromo = kode
    Jika kode = "FILM15K"
        potongan = 15000
        kodePromo = kode
    Jika tidak
        Tampilkan "Kode promo tidak valid, lanjut tanpa promo"
    Jika potongan > subtotal
        potongan = subtotal
totalBayar = subtotal - potongan

// =========================
// 12. Cek ringkasan pesanan & harga total
// =========================
Tampilkan:
    Pemesan
    Bioskop & kota
    Film
    Jadwal (tanggal & jam)
    Kursi
Tampilkan hargaTiket (jumlahTiket x)
Untuk setiap item di pesanFnB
    Tampilkan nama, jumlah, subtotal
Tampilkan biayaLayanan
Tampilkan promo (kodePromo) dan potongan
Tampilkan totalBayar

// =========================
// 13. Pilih metode & lakukan pembayaran
// =========================
lunas = false
batal = false
Selama belum lunas dan belum batal
    Tampilkan daftar metode pembayaran
    Input m (1-4)
    metode = namaMetode[m]
    refID = "PAY" + kode metode (EWL/VA/CC/QRS) + angkaEmpatDigit(random(0,9999))
    Tampilkan metode, refID, nominal totalBayar
    Tampilkan "Silakan lakukan pembayaran melalui " + metode

    Tampilkan "Hasil pembayaran (1 = Berhasil, 2 = Gagal/Belum)"
    Input hasil
    Jika hasil = 1
        lunas = true
    Jika tidak
        Jika (waktuSekarang - waktuKunci) >= BATAS_KUNCI_DETIK
            batal = true
        Jika tidak
            Tampilkan "Pembayaran belum berhasil, silakan pilih metode lagi"

Jika batal
    Tampilkan "Batas waktu pembayaran habis"
    Tampilkan "Pesanan dibatalkan & kursi dilepas"
    Selesai

// =========================
// 14. Sistem membuat e-ticket & kode QR, lalu kirim
// =========================
nomorPesanan = ambilNomorPesanan()
kodeQR = "QR-" + angkaEmpatDigit(nomorPesanan) + "-" + angkaEmpatDigit(random(0,9999))
namaFile = "TIKET" + angkaEmpatDigit(nomorPesanan) + ".txt"

Susun e-ticket:
    No. Pesanan, Ref Bayar & metode
    Pemesan, Bioskop, Film
    Jadwal, Kursi
    Total Bayar
    Status = "LUNAS"
    Kode QR
Tampilkan e-ticket
Simpan e-ticket ke namaFile
Tampilkan "E-ticket dikirim ke email pengguna dan disimpan di namaFile"

// =========================
// 15. Datang ke bioskop & scan QR di gate
// =========================
Tampilkan "Datang ke bioskop sesuai jadwal"
Tampilkan "Tekan Enter jika sudah tiba di gate..."
Input Enter

qrValid = false
Selama belum qrValid
    Input scan (kode QR)
    qrValid = (keHurufBesar(scan) = kodeQR)
    Jika belum qrValid
        Tampilkan "QR tidak valid!"
        Tampilkan "Hubungi petugas/customer service, lalu lakukan verifikasi ulang"

// =========================
// 16. Masuk studio & menonton film
// =========================
Tampilkan "QR valid. Silakan masuk studio dan selamat menonton " + judul film
Selesai