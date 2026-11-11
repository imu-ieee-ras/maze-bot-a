import serial
import csv
import time
from datetime import datetime

# Serial Port Config (HC-05 Bluetooth or USB Serial)
SERIAL_PORT = '/dev/ttyUSB0'  # Adjust based on system (/dev/rfcomm0 for Linux Bluetooth)
BAUD_RATE = 9600
CSV_FILE = 'robot_telemetry_log.csv'

def main():
    print("==========================================")
    print("   BUFO ROBOTAKSI - TELEMETRY CLI SYSTEM  ")
    print("==========================================")
    
    # Initialize CSV Log File
    with open(CSV_FILE, mode='w', newline='') as file:
        writer = csv.writer(file)
        writer.writerow(["Timestamp", "Left_cm", "Front_cm", "Right_cm", "Raw_Data"])
    
    print(f"[+] Telemetry CSV log initialized: {CSV_FILE}")

    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        print(f"[+] Connected to {SERIAL_PORT}. Awaiting stream...\n")
        time.sleep(2)

        while True:
            if ser.in_waiting > 0:
                raw_data = ser.readline().decode('utf-8', errors='ignore').strip()
                timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

                if raw_data:
                    # Live Terminal View
                    print(f"[{timestamp}] Telemetry -> {raw_data}")

                    # Parse and Save to CSV
                    left, front, right = "N/A", "N/A", "N/A"
                    parts = raw_data.split()
                    for part in parts:
                        if part.startswith("L:"): left = part.split(":")[1]
                        elif part.startswith("F:"): front = part.split(":")[1]
                        elif part.startswith("R:"): right = part.split(":")[1]

                    with open(CSV_FILE, mode='a', newline='') as file:
                        writer = csv.writer(file)
                        writer.writerow([timestamp, left, front, right, raw_data])

    except KeyboardInterrupt:
        print("\n[-] Session terminated by user.")
    except Exception as e:
        print(f"\n[!] Serial Port Error: {e}")

if __name__ == "__main__":
    main()
