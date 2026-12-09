const mqtt = require('mqtt');
const mysql = require('mysql2');

// 1. Konfigurasi Koneksi Database
const db = mysql.createConnection({
    host: 'localhost',
    user: 'root', // Sesuaikan dengan user database Anda
    password: '', // Sesuaikan dengan password database Anda
    database: 'smart_parking_db'
});

db.connect((err) => {
    if (err) throw err;
    console.log("Database MySQL Terkoneksi!");
});

// 2. Konfigurasi Koneksi MQTT (Menggunakan public broker HiveMQ untuk testing)
const client = mqtt.connect('mqtt://broker.hivemq.com');

client.on('connect', () => {
    console.log("Terhubung ke MQTT Broker");
    // Subscribe ke topik parkir
    client.subscribe('kampus/parkir/data');
});

// Variabel penampung status sementara
let statusSlot1 = "KOSONG";
let statusSlot2 = "KOSONG";

// 3. Menerima Data dari ESP32 dan Menyimpan ke Database
client.on('message', (topic, message) => {
    if (topic === 'kampus/parkir/data') {
        // Contoh format pesan dari ESP32: "1,0" (Slot 1 Terisi, Slot 2 Kosong)
        const data = message.toString().split(',');
        statusSlot1 = data[0] === '1' ? 'TERISI' : 'KOSONG';
        statusSlot2 = data[1] === '1' ? 'TERISI' : 'KOSONG';

        console.log(`Update Diterima -> Slot 1: ${statusSlot1} | Slot 2: ${statusSlot2}`);

        // Simpan ke Database
        const sql = "INSERT INTO log_parkir (slot1_status, slot2_status) VALUES (?, ?)";
        db.query(sql, [statusSlot1, statusSlot2], (err, result) => {
            if (err) throw err;
            console.log("Data berhasil disimpan ke database!");
        });
    }
});