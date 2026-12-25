import os
import time
import requests
from pathlib import Path

BLYNK_TOKEN = os.getenv("BLYNK_AUTH_TOKEN")
BLYNK_URL = "https://blynk.cloud/external/api/update"
LOG_FILE = Path("wokwi_capture.log")

if not BLYNK_TOKEN:
    raise SystemExit("ERROR: BLYNK_AUTH_TOKEN is not set.")

def read_latest_values():
    latest_values = {}

    if not LOG_FILE.exists():
        return latest_values

    with LOG_FILE.open("r", encoding="utf-8") as file:
        for line in file:
            parts = line.strip().split(",", 2)

            if len(parts) == 3 and parts[0] == "BLYNK":
                pin = parts[1].strip()
                value = parts[2].strip()

                if pin in [f"V{i}" for i in range(11)]:
                    latest_values[pin] = value

    return latest_values


def send_to_blynk(pin, value):
    try:
        response = requests.get(
            BLYNK_URL,
            params={
                "token": BLYNK_TOKEN,
                pin.lower(): value
            },
            timeout=10
        )

        if response.status_code == 200:
            print(f"SUCCESS: {pin} updated")
        else:
            print(f"ERROR: {pin} HTTP {response.status_code}")

    except requests.RequestException as error:
        print(f"ERROR: {pin}: {error}")


def main():
    print("EV BMS - AUTOMATIC BLYNK BRIDGE")
    print("Uploading every 5 seconds.")
    print("Press CTRL+C to stop.")

    while True:
        latest_values = read_latest_values()

        if latest_values:
            print("\nSending latest BMS values...")

            for i in range(11):
                pin = f"V{i}"

                if pin in latest_values:
                    send_to_blynk(pin, latest_values[pin])
                else:
                    print(f"WARNING: {pin} not found.")
        else:
            print("Waiting for Wokwi BMS data...")

        time.sleep(5)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nBlynk bridge stopped.")