// Script halaman proyek SSI1144
document.addEventListener("DOMContentLoaded", function () {
    // Menampilkan source code C++ langsung di halaman (uas.html)
    var kode = document.getElementById("uas-source-code");
    if (!kode) return;

    var utama = kode.getAttribute("data-source") || "sistem_nilai_uas.cpp";
    // Dicoba berurutan: root repo dulu, lalu folder hasil ekstrak ZIP
    var kandidat = [utama, "UAS_Alpro_v2.0/" + utama];

    function muat(i) {
        if (i >= kandidat.length) {
            kode.textContent = "Kode tidak dapat dimuat. Pastikan file " + utama +
                " ada di repository, atau buka tautan source code di atas.";
            return;
        }
        fetch(kandidat[i])
            .then(function (response) {
                if (!response.ok) { throw new Error("HTTP " + response.status); }
                return response.text();
            })
            .then(function (teks) { kode.textContent = teks; })
            .catch(function () { muat(i + 1); });
    }
    muat(0);
});