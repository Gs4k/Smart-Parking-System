SmartPark - IoT Smart Parking System

SmartPark adalah sistem manajemen dan pemantauan parkir pintar berbasis Internet of Things (IoT). Sistem ini mengotomatisasi akses gerbang masuk/keluar menggunakan RFID dan sensor Infrared, memantau ketersediaan slot parkir menggunakan sensor ultrasonik, serta menampilkan data secara real-time melalui Web Dashboard.

Arsitektur Sistem

Proyek ini menggunakan arsitektur IoT terdistribusi dengan alur data sebagai berikut:

ESP32 Node A (Sensor & Gate): Membaca kartu RFID, sensor IR gerbang, dan 2 sensor ultrasonik slot parkir, lalu mengirimkan data via protokol MQTT.

ESP32 Node B (Actuator): Menerima perintah dari MQTT untuk menggerakkan motor Servo (palang pintu) dan Buzzer.

MQTT Broker (Mosquitto): Server perantara pesan lokal yang menghubungkan kedua ESP32 dengan server komputer.

Python Bridge (bridge.py): Berlangganan (subscribe) ke topik MQTT dan menyimpan log aktivitas serta status slot ke dalam database MySQL.

Web Dashboard (index.php & api.php): Antarmuka berbasis web (PHP & Tailwind CSS) yang memperbarui status slot dan log kendaraan secara real-time tanpa perlu refresh halaman.

📁 Struktur File Utama

esp_a.ino — Kode program mikrokontroler untuk pembacaan sensor dan RFID.

esp_b.ino — Kode program mikrokontroler untuk kontrol palang pintu (Servo) dan Buzzer.

bridge.py — Skrip Python untuk menghubungkan data dari MQTT Broker ke database MySQL.

api.php — API penghubung yang mengambil data dari MySQL dan mengubahnya menjadi format JSON.

index.php — Tampilan utama Admin Console untuk memantau status parkir secara live.

🚀 Cara Menjalankan Sistem

Jalankan Web Server & Database:

Buka XAMPP Control Panel, lalu klik Start pada modul Apache dan MySQL.

Pastikan database db_smart_park beserta tabel tb_slot dan tb_log sudah tersedia di phpMyAdmin.

Jalankan MQTT Broker:

Pastikan layanan Mosquitto Broker berjalan di latar belakang (bisa dicek melalui Services di Windows) dan mengizinkan koneksi jaringan lokal (port 1883).

Jalankan Python Bridge:

Buka terminal/CMD pada folder proyek, lalu jalankan perintah:

python bridge.py


Biarkan jendela terminal tetap terbuka selama sistem beroperasi.

Nyalakan Perangkat Keras (ESP32):

Hubungkan ESP A dan ESP B ke sumber daya. Pastikan keduanya terhubung ke jaringan Wi-Fi dan mengarah ke alamat IP laptop yang menjalankan Mosquitto.

Buka Dashboard:

Buka browser dan akses alamat: http://localhost/smartparking/

Link video pengetesan:
https://drive.google.com/file/d/1y6fVnR1y7h2kW1NSd-ilt38AZB6rtzUt/view?usp=drive_link
