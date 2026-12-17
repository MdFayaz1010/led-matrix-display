import serial
import time

# Update COM port (e.g., 'COM3' on Windows or '/dev/ttyUSB0' / '/dev/ttyACM0' on Linux/Mac)
SERIAL_PORT = 'COM3'
BAUD_RATE = 9600

def main():
    print("========================================")
    print("  LED MATRIX MESSAGE CONTROLLER (PC)    ")
    print("========================================")
    print("Commands:")
    print(" - Type any text and press Enter to scroll it")
    print(" - Type !B0 to !B15 to set brightness (e.g. !B10)")
    print(" - Type 'exit' to quit\n")

    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        time.sleep(2) # Wait for Arduino reset

        while True:
            msg = input("Enter message > ").strip()
            if msg.lower() == 'exit':
                break
            if msg:
                ser.write((msg + '\n').encode('utf-8'))
                time.sleep(0.1)
                while ser.in_waiting > 0:
                    resp = ser.readline().decode('utf-8', errors='ignore').strip()
                    print(f"[ARDUINO] {resp}")

    except serial.SerialException as e:
        print(f"Serial Error: {e}. Check COM port and close Arduino Serial Monitor.")
    except KeyboardInterrupt:
        print("\nController closed safely.")

if __name__ == "__main__":
    main()
