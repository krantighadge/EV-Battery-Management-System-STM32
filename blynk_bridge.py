
import os
import time
import requests
from pathlib import Path

BLYNK_TOKEN = os.getenv("BLYNK_AUTH_TOKEN")
BLYNK_URL = "https://blynk.cloud/external/api/update"
EVENT_URL = "https://blynk.cloud/external/api/logEvent"

LOG_FILE = Path("wokwi_capture.log")
PROCESSED_FILE = Path("blynk_processed_events.txt")

EVENT_CODE = "bms_state_transition"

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
            print(f"ERROR: {pin} HTTP {response.status_code}: {response.text}")

    except requests.RequestException as error:
        print(f"ERROR: {pin}: {error}")


def read_processed_events():
    if not PROCESSED_FILE.exists():
        return set()

    return set(PROCESSED_FILE.read_text(encoding="utf-8").splitlines())


def send_fsm_events():
    if not LOG_FILE.exists():
        return

    processed = read_processed_events()

    with LOG_FILE.open("r", encoding="utf-8") as file:
        for line in file:
            if "FSM_LOG: TIME=" not in line:
                continue

            event_key = line.strip()

            if not event_key or event_key in processed:
                continue

            try:
                fields = dict(
                    item.split("=", 1)
                    for item in event_key.split()
                    if "=" in item
                )

                required = ["TIME", "PREV", "NEW", "FAULT_ID", "SOURCE"]

                if not all(key in fields for key in required):
                    print("WARNING: Incomplete FSM event:", event_key)
                    continue

                description = (
                    f"Time: {fields['TIME']} ms | "
                    f"Previous: {fields['PREV']} | "
                    f"New: {fields['NEW']} | "
                    f"Fault ID: {fields['FAULT_ID']} | "
                    f"Source: {fields['SOURCE']}"
                )

                response = requests.get(
                    EVENT_URL,
                    params={
                        "token": BLYNK_TOKEN,
                        "code": EVENT_CODE,
                        "description": description
                    },
                    timeout=10
                )

                if response.status_code == 200:
                    print("SUCCESS: FSM transition event uploaded")
                    with PROCESSED_FILE.open("a", encoding="utf-8") as history:
                        history.write(event_key + "\n")
                    processed.add(event_key)
                else:
                    print(
                        "ERROR: FSM event HTTP",
                        response.status_code,
                        response.text
                    )

            except (ValueError, requests.RequestException) as error:
                print("ERROR: FSM event:", error)


def main():
    print("EV BMS - ENTERPRISE BLYNK BRIDGE")
    print("Telemetry interval: 5 seconds")
    print("FSM transition event monitoring enabled.")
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

            send_fsm_events()

        else:
            print("Waiting for Wokwi BMS data...")

        time.sleep(5)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nBlynk bridge stopped.")
