import asyncio
from bleak import BleakScanner, BleakClient

DEVICE_NAME = "NeoMotion_Belt"
CHAR_MAX_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a9"

def callback(sender, data):
    try:
        decoded_data = data.decode('utf-8')
        print(f"MAX30102 Data: {decoded_data}")
    except:
        print(f"MAX30102 Data (raw): {data}")

async def main():
    print(f"Scanning for {DEVICE_NAME}...")
    target_device = None
    
    devices = await BleakScanner.discover(timeout=5.0)
    for d in devices:
        if d.name == DEVICE_NAME:
            target_device = d
            break
            
    if not target_device:
        print(f"Could not find '{DEVICE_NAME}'.")
        return
        
    print(f"Found {DEVICE_NAME} ({target_device.address}). Connecting...")
    
    try:
        async with BleakClient(target_device) as client:
            print("Connected! Subscribing to MAX30102 characteristic...")
            await client.start_notify(CHAR_MAX_UUID, callback)
            print("Listening for MAX30102 data... (Press Ctrl+C to stop)")
            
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
        print("\nStopped by user.")
