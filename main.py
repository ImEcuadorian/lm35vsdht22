import serial
import csv
from datetime import datetime

PUERTO = "COM5"
BAUDIOS = 9600

archivo_csv = "datos_sensores.csv"

arduino = serial.Serial(PUERTO, BAUDIOS, timeout=1)

with open(archivo_csv, mode="w", newline="", encoding="utf-8") as archivo:
    escritor = csv.writer(archivo)

    escritor.writerow([
        "Fecha_Hora",
        "LM35_C",
        "DHT22_C",
        "Error_C",
        "LM35_F",
        "DHT22_F",
        "Error_F",
        "Humedad"
    ])

    print("Guardando datos en CSV...")
    print("Presiona CTRL + C para detener.")

    while True:
        linea = arduino.readline().decode("utf-8", errors="ignore").strip()

        if not linea:
            continue

        if linea.startswith("LM35_C") or linea.startswith("ERROR"):
            print(linea)
            continue

        datos = linea.split(",")

        if len(datos) == 7:
            fecha_hora = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            escritor.writerow([fecha_hora] + datos)
            archivo.flush()

            print(fecha_hora, datos)