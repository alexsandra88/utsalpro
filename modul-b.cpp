<!DOCTYPE html>
<html lang="id">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Modul B - Pengelolaan dan Rekapitulasi | SSI1144</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css" rel="stylesheet">
    <link rel="stylesheet" href="assets/css/style.css">
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
</head>
<body>

    <nav class="navbar navbar-expand-lg navbar-dark bg-dark sticky-top shadow-sm">
        <div class="container">
            <a class="navbar-brand fw-bold" href="index.html"><i class="fa-solid fa-graduation-cap text-primary"></i> SSI1144 Proyek UTS &amp; UAS</a>
            <button class="navbar-toggler" type="button" data-bs-toggle="collapse" data-bs-target="#navbarNav"><span class="navbar-toggler-icon"></span></button>
            <div class="collapse navbar-collapse" id="navbarNav">
                <ul class="navbar-nav ms-auto">
                    <li class="nav-item"><a class="nav-link" href="index.html"><i class="fa-solid fa-house"></i> Beranda</a></li>
                    <li class="nav-item"><a class="nav-link" href="analisis-masalah.html"><i class="fa-solid fa-brain"></i> Analisis Masalah</a></li>
                    <li class="nav-item"><a class="nav-link" href="modul-a.html"><i class="fa-solid fa-microchip"></i> Modul A</a></li>
                    <li class="nav-item"><a class="nav-link active" href="modul-b.html"><i class="fa-solid fa-chart-pie"></i> Modul B</a></li>
                    <li class="nav-item"><a class="nav-link" href="program-terintegrasi.html"><i class="fa-solid fa-network-wired"></i> Program Integrasi</a></li>
                    <li class="nav-item"><a class="nav-link" href="refleksi.html"><i class="fa-solid fa-clipboard-check"></i> Refleksi &amp; AI</a></li>
                    <li class="nav-item"><a class="nav-link" href="uas.html"><i class="fa-solid fa-code"></i> UAS v2.0</a></li>
                </ul>
            </div>
        </div>
    </nav>

    <header class="py-5 text-white" style="background: linear-gradient(135deg, #0d1b2a, #1b263b, #415a77);">
        <div class="container text-center">
            <span class="badge bg-warning text-dark px-3 py-2 mb-3 text-uppercase font-monospace">Modul B &bull; UTS</span>
            <h1 class="display-6 fw-bold">Pengelolaan dan Rekapitulasi</h1>
            <p class="lead text-light mb-0">Studi Kasus 03: Sistem Pengolahan Nilai Mata Kuliah</p>
        </div>
    </header>

    <main class="container my-5">

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-bullseye me-2"></i>Tujuan dan Kontributor</h5></div>
            <div class="card-body p-4">
                <p>Modul B mengelola beberapa data mahasiswa melalui menu, termasuk penambahan, pencarian berdasarkan NIM, perubahan nilai, penampilan seluruh data, rekapitulasi, dan keluar dari program.</p>
                <p class="mb-0"><strong>Kontributor:</strong> Hita Galuh Tianruci (322610005) &bull; <strong>Source code:</strong> <a href="modul-b.cpp" target="_blank">modul-b.cpp</a></p>
            </div>
        </section>

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-list me-2"></i>Input dan Menu</h5></div>
            <div class="card-body p-4">
                <div class="table-responsive">
                    <table class="table table-bordered table-sm align-middle">
                        <thead class="table-light"><tr><th>Pilihan</th><th>Fungsi</th><th>Data utama</th></tr></thead>
                        <tbody>
                            <tr><td>1</td><td>Tambah mahasiswa</td><td>NIM, nama, jenis, tugas, kuis, UTS, UAS, kehadiran</td></tr>
                            <tr><td>2</td><td>Cari mahasiswa</td><td>NIM yang dicari</td></tr>
                            <tr><td>3</td><td>Ubah nilai</td><td>NIM dan nilai baru</td></tr>
                            <tr><td>4</td><td>Tampilkan semua</td><td>Tidak ada input tambahan</td></tr>
                            <tr><td>5</td><td>Rekapitulasi</td><td>Statistik seluruh data</td></tr>
                            <tr><td>0</td><td>Keluar</td><td>Mengakhiri program</td></tr>
                        </tbody>
                    </table>
                </div>
                <h6 class="fw-bold mt-3">Proses</h6>
                <ul class="small mb-0">
                    <li>Menampilkan menu utama dan menerima pilihan.</li>
                    <li>Memeriksa NIM duplikat ketika data baru ditambahkan.</li>
                    <li>Memvalidasi jenis mahasiswa dan rentang nilai.</li>
                    <li>Mencari atau mengubah data berdasarkan NIM.</li>
                    <li>Menghitung jumlah mahasiswa, lulus/tidak lulus, rata-rata, tertinggi/terendah, dan kategori.</li>
                    <li>Mengulang menu sampai pengguna memilih 0.</li>
                </ul>
            </div>
        </section>

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-file-code me-2"></i>Pseudocode dan Flowchart</h5></div>
            <div class="card-body p-4">
                <pre class="bg-dark text-light p-3 rounded small mb-0"><code>MULAI
SELAMA pilihan != 0
  TAMPILKAN menu; INPUT pilihan
  PILIH pilihan
    1: INPUT NIM/nama; cek duplikat
       INPUT jenis dan nilai; validasi 0..100
       HITUNG nilai akhir sesuai bobot final
       TENTUKAN kategori dan status; SIMPAN data
    2: INPUT NIM; cari dan tampilkan jika ditemukan
    3: INPUT NIM; jika ditemukan input nilai baru
       hitung ulang nilai, kategori, dan status
    4: jika daftar kosong tampilkan pesan
       selain itu tampilkan seluruh mahasiswa
    5: jika daftar kosong tampilkan pesan
       selain itu hitung total, rata-rata, min, max,
       jumlah lulus/tidak lulus dan kategori
    0: tampilkan pesan selesai
    LAINNYA: tampilkan pilihan tidak tersedia
AKHIR SELAMA
SELESAI</code></pre>
                <h6 class="fw-bold mt-4">Flowchart Modul B</h6>
                <div class="text-center"><img src="flowchart_modul_b_pengolahan_nilai.jpeg" alt="Flowchart Modul B" class="img-fluid border rounded" style="max-height: 700px;"></div>
            </div>
        </section>

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-scale-balanced me-2"></i>Hal yang Diverifikasi dan Penyelesaiannya di UAS</h5></div>
            <div class="card-body p-4">
                <div class="table-responsive">
                    <table class="table table-bordered table-sm align-middle">
                        <thead class="table-light"><tr><th>Hal</th><th>Yang tertulis pada bahan UTS</th><th>Penyelesaian di UAS v2.0</th></tr></thead>
                        <tbody>
                            <tr><td>Bobot</td><td>Modul A: 20/15/30/35; Modul B: 20/20/30/30</td><td>Satu aturan: 20/15/30/35</td></tr>
                            <tr><td>Kategori</td><td>Modul A: A/B+/B/C+/C/D/E; Modul B: A/B/C/D/E</td><td>Satu skema 7 kategori (Modul A)</td></tr>
                            <tr><td>Kelulusan</td><td>Reguler memeriksa kehadiran; dispensasi selalu lolos</td><td>Reguler 75%; dispensasi memakai batas kehadiran khusus dari dosen</td></tr>
                            <tr><td>Ubah nilai</td><td>Hanya menghitung ulang nilai akhir</td><td>Nilai akhir, kategori, dan status dihitung ulang</td></tr>
                            <tr><td>Daftar kosong</td><td>Pesan jika belum ada data</td><td>Pesan data kosong; rata-rata tidak dibagi nol</td></tr>
                        </tbody>
                    </table>
                </div>
            </div>
        </section>

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-vial me-2"></i>Rencana Pengujian Modul B</h5></div>
            <div class="card-body p-4">
                <div class="table-responsive">
                    <table class="table table-bordered table-sm align-middle">
                        <thead class="table-light"><tr><th>No</th><th>Skenario</th><th>Input/langkah</th><th>Hasil yang diharapkan</th></tr></thead>
                        <tbody>
                            <tr><td>1</td><td>Tambah valid</td><td>Pilih 1, NIM baru, jenis valid, nilai 0&ndash;100</td><td>Data tersimpan dan dihitung</td></tr>
                            <tr><td>2</td><td>NIM duplikat</td><td>Tambah dengan NIM yang sudah ada</td><td>Ditolak; record kedua tidak dibuat</td></tr>
                            <tr><td>3</td><td>Nilai di luar rentang</td><td>Masukkan 101 atau -1</td><td>Ditolak dan diminta input ulang</td></tr>
                            <tr><td>4</td><td>Cari data ada</td><td>Pilih 2 dan NIM yang ada</td><td>Data yang sesuai ditampilkan</td></tr>
                            <tr><td>5</td><td>Cari data tidak ada</td><td>Pilih 2 dan NIM tak terdaftar</td><td>Pesan tidak ditemukan</td></tr>
                            <tr><td>6</td><td>Ubah nilai</td><td>Pilih 3, NIM valid, nilai baru</td><td>Data dan semua hasil turunan diperbarui</td></tr>
                            <tr><td>7</td><td>Tampilkan semua</td><td>Pilih 4 setelah tambah data</td><td>Semua record ditampilkan</td></tr>
                            <tr><td>8</td><td>Rekapitulasi</td><td>Pilih 5 setelah data tersedia</td><td>Total, lulus, tidak lulus, rata-rata, max/min, kategori</td></tr>
                            <tr><td>9</td><td>Rekap kosong</td><td>Pilih 5 sebelum ada data</td><td>Pesan daftar kosong; tidak ada pembagian nol</td></tr>
                            <tr><td>10</td><td>Menu tidak valid</td><td>Masukkan pilihan 9</td><td>Pesan pilihan tidak tersedia</td></tr>
                            <tr><td>11</td><td>Keluar</td><td>Pilih 0</td><td>Program berakhir normal</td></tr>
                        </tbody>
                    </table>
                </div>
                <div class="alert alert-info small mt-3 mb-0">Tabel di atas adalah rencana uji UTS. Hasil pengujian program versi final (18 skenario, hasil aktual) ada di <a href="uas.html#s7">Dokumentasi UAS bagian Pengujian</a>.</div>
            </div>
        </section>

        <section class="card shadow-sm border-0 mb-4">
            <div class="card-header bg-primary text-white"><h5 class="mb-0 fw-bold"><i class="fa-solid fa-table me-2"></i>Trace Table Rekapitulasi (contoh)</h5></div>
            <div class="card-body p-4">
                <div class="table-responsive">
                    <table class="table table-bordered table-sm align-middle">
                        <thead class="table-light"><tr><th>Data</th><th>Nilai akhir</th><th>Total sementara</th><th>Tertinggi</th><th>Terendah</th><th>Jumlah lulus</th></tr></thead>
                        <tbody>
                            <tr><td>Andi</td><td>82.50</td><td>82.50</td><td>82.50</td><td>82.50</td><td>1</td></tr>
                            <tr><td>Ayman</td><td>72.00</td><td>154.50</td><td>82.50</td><td>72.00</td><td>2</td></tr>
                            <tr><td>Akhir loop</td><td>-</td><td>154.50</td><td>82.50</td><td>72.00</td><td>2</td></tr>
                        </tbody>
                    </table>
                </div>
                <h6 class="fw-bold mt-4">Bukti Kontributor</h6>
                <img src="bukti-contributors/contributor-b.png" alt="Bukti kontributor Modul B" class="img-fluid border rounded" style="max-height: 360px;">
            </div>
        </section>

        <div class="d-flex justify-content-between">
            <a href="modul-a.html" class="btn btn-outline-primary">&larr; Modul A</a>
            <a href="program-terintegrasi.html" class="btn btn-outline-secondary">Program Terintegrasi &rarr;</a>
        </div>
    </main>

    <footer class="py-4 bg-dark text-white text-center mt-5">
        <div class="container">
            <p class="m-0 mb-1 fw-bold">Proyek UTS &amp; UAS Algoritma &amp; Pengantar Pemrograman (SSI1144)</p>
            <p class="m-0 text-white-50 small">Program Studi Sistem Informasi &bull; Fakultas Teknologi dan Desain &bull; Universitas Ma Chung</p>
        </div>
    </footer>

    <script src="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/js/bootstrap.bundle.min.js"></script>
    <script src="assets/js/script.js"></script>
</body>
</html>