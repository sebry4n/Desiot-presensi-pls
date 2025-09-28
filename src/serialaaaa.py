import serial
import requests
import time


ser = serial.Serial("COM26", 115200, timeout=2)  


# ThingSpeak API
WRITE_API_KEY = "196N8684CTA8RI7C" 
URL = "https://api.thingspeak.com/update"

while True:
    try:
        line = ser.readline().decode("utf-8").strip()
        if not line:
            continue

        parts = line.split(",")
        if len(parts) != 3:
            print("Bad line:", line)
            continue

        dht_temp, dht_hum, lm35_temp = parts
        print(f"📡 DHT Temp: {dht_temp} °C, Hum: {dht_hum} %, LM35: {lm35_temp} °C")

        # Send to ThingSpeak
        payload = {
            "api_key": WRITE_API_KEY,
            "field1": dht_temp,
            "field2": dht_hum,
            "field3": lm35_temp
        }
        response = requests.get(URL, params=payload)

        if response.status_code == 200:
            print("Sent to ThingSpeak. Entry ID:", response.text)
        else:
            print("Error:", response.status_code, response.text)

        time.sleep(20) 
    except Exception as e:
        print("Error:", e)
        time.sleep(5)