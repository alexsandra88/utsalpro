// Script halaman proyek SSI1144
document.addEventListener("DOMContentLoaded", function () {
    // Menampilkan source code C++ langsung di halaman
    var kode = document.getElementById("uas-source-code");
    if (kode) {
        var file = kode.getAttribute("data-source") || "sistem_nilai_uas.cpp";
        fetch(file)
            .then(function (response) {
                if (!response.ok) { throw new Error("HTTP " + response.status); }
                return response.text();
            })
            .then(function (teks) { kode.textContent = teks; })
            .catch(function (error) {
                console.error("Gagal memuat " + file + ":", error);
                kode.textContent = "Kode tidak dapat dimuat. Buka tautan source code untuk melihat atau mengunduh file.";
            });
    }
});