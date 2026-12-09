<?php
// Koneksi ke gudang db_smart_park
$conn = new mysqli("localhost", "root", "", "db_smart_park");

// Ambil isi dari tb_slot
$slots = [];
$res_slot = $conn->query("SELECT * FROM tb_slot");
while ($row = $res_slot->fetch_assoc()) {
    $slots[$row['id_slot']] = $row['status_slot'];
}

// Ambil isi dari tb_log (5 aktivitas terbaru)
$logs = [];
$res_log = $conn->query("SELECT * FROM tb_log ORDER BY waktu DESC LIMIT 5");
while ($row = $res_log->fetch_assoc()) {
    $logs[] = $row;
}

// Kirim data dalam format JSON
header('Content-Type: application/json');
echo json_encode(["slots" => $slots, "logs" => $logs]);

$conn->close();
?>