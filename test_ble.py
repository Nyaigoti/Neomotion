import asyncio
import time
from bleak import BleakScanner, BleakClient

DEVICE_NAME = "NeoMotion_Belt"

# Characteristic UUIDs defined in Config.h
CHAR_ECG_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"
CHAR_MAX_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a9"
CHAR_MPU_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26aa"

counts = {"ECG": 0, "MAX": 0, "MPU": 0}
latest_data = {"ECG": "", "MAX": "", "MPU": ""}
last_print_time = time.time()

def make_callback(name):
    def callback(sender, data):
        global last_print_time
        
        counts[name] += 1
        try:
            latest_data[name] = data.decode('utf-8')
        except:
            latest_data[name] = str(data)
            
        current_time = time.time()
        # Print stats every 1 second
        if current_time - last_print_time >= 1.0:
            print("\n" + "="*40)
            print(f"    BLE TRANSMISSION RATES & DATA    ")
            print("="*40)
            print(f"ECG Rate: {counts['ECG']:>3} Hz  | Latest: {latest_data['ECG']}")
            print(f"MAX Rate: {counts['MAX']:>3} Hz  | Latest: {latest_data['MAX']}")
            print(f"MPU Rate: {counts['MPU']:>3} Hz  | Latest: {latest_data['MPU']}")
            print("="*40)
            
            # Reset counters
            counts["ECG"] = 0
            counts["MAX"] = 0
            counts["MPU"] = 0
            last_print_time = current_time
            
    return callback

async def main():
    print(f"Scanning for {DEVICE_NAME}...")
    target_device = None
    
    # Scan for a few seconds
    devices = await BleakScanner.discover(timeout=5.0)
    for d in devices:
        if d.name == DEVICE_NAME:
            target_device = d
            break
            
    if not target_device:
        print(f"Could not find '{DEVICE_NAME}'.")
        print("Please make sure the ESP32 is powered on, flashed with the latest code, and in range.")
        return
        
    print(f"Found {DEVICE_NAME} ({target_device.address}). Connecting...")
    
    try:
        async with BleakClient(target_device) as client:
            print("Connected! Subscribing to characteristics...")
            
            await client.start_notify(CHAR_ECG_UUID, make_callback("ECG"))
            await client.start_notify(CHAR_MAX_UUID, make_callback("MAX"))
            await client.start_notify(CHAR_MPU_UUID, make_callback("MPU"))
            
            print("Listening for data... (Press Ctrl+C to stop)")
            
            # Keep the script running to receive notifications
            while True:
                await asyncio.sleep(1.0)
                
    except asyncio.CancelledError:
        print("\nDisconnecting...")
    except Exception as e:
        print(f"\nError: {e}")

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nTest manually stopped by user.")
