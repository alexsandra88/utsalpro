// Script Kustom untuk AlgoBlog

document.addEventListener("DOMContentLoaded", function() {
    // Menambahkan fungsi pencarian sederhana yang hanya memunculkan alert (sebagai mockup)
    const searchBtn = document.getElementById("button-search");
    if(searchBtn) {
        searchBtn.addEventListener("click", function() {
            const input = document.querySelector(".input-group input").value;
            if(input.trim() !== "") {
                alert("Pencarian untuk: " + input + "\n(Fitur backend belum diimplementasikan)");
            } else {
                alert("Silakan masukkan kata kunci pencarian!");
            }
        });
    }

    const sourceCode = document.getElementById("uas-source-code");
    if(sourceCode) {
        fetch("studi_kasus_uas.cpp")
            .then(function(response) {
                if(!response.ok) {
                    throw new Error("HTTP " + response.status);
                }
                return response.text();
            })
            .then(function(code) {
                sourceCode.textContent = code;
            })
            .catch(function(error) {
                console.error("Gagal memuat studi_kasus_uas.cpp:", error);
                sourceCode.textContent = "Kode tidak dapat dimuat. Buka tautan Kode Utama (.cpp) untuk melihat atau mengunduh file.";
            });
    }

    console.log("AlgoBlog Script Dimuat dengan Sukses!");
});
