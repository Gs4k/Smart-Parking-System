import paho.mqtt.client as mqtt
import mysql.connector

db_config = {
    "host": "localhost",
    "user": "root",
    "password": "",
    "database": "db_smart_park"
}

def on_connect(client, userdata, flags, rc):
    print("Bridge Aktif! Terhubung ke Server MQTT Pribadi.")
    client.subscribe("parking/#")

def on_message(client, userdata, msg):
    topik = msg.topic
    pesan = msg.payload.decode("utf-8").strip()
    print(f"Data Masuk dari ESP32: {topik} -> {pesan}")

    try:
        conn = mysql.connector.connect(**db_config)
        cursor = conn.cursor()

        if topik == "parking/slot1":
            cursor.execute("UPDATE tb_slot SET status_slot=%s WHERE id_slot='S1'", (pesan,))
        elif topik == "parking/slot2":
            cursor.execute("UPDATE tb_slot SET status_slot=%s WHERE id_slot='S2'", (pesan,))
        elif topik == "parking/gate":
            cursor.execute("INSERT INTO tb_log (keterangan) VALUES (%s)", (pesan,))

        conn.commit()
        cursor.close()
        conn.close()
    except Exception as e:
        print(f"Error Database: {e}")

client = mqtt.Client()

# === FUNGSI LOGIN MQTT ===
client.username_pw_set("myiot", "12345678")

client.on_connect = on_connect
client.on_message = on_message

# === ALAMAT SERVER BARU ===
client.connect("103.175.219.148", 1883, 60)
client.loop_forever()