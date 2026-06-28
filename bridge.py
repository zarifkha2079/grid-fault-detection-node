"""
bridge.py  —  Grid Fault Detector serial-to-WebSocket bridge

Install once:
    pip install pyserial websockets

Run (change COM port to match Device Manager):
    python bridge.py --port COM3

Then open dashboard.html in your browser.
"""

import asyncio, json, argparse, serial

CLIENTS: set = set()


async def serial_reader(port: str, baud: int):
    ser = serial.Serial(port, baud, timeout=1)
    print(f"[bridge] Serial open  : {port} @ {baud}")
    loop = asyncio.get_event_loop()

    while True:
        raw  = await loop.run_in_executor(None, ser.readline)
        line = raw.decode("utf-8", errors="ignore").strip()

        if not line.startswith("{"):   # skip boot message and blank lines
            if line:
                print(f"[arduino] {line}")
            continue

        try:
            data = json.loads(line)
        except json.JSONDecodeError:
            print(f"[bridge] bad JSON: {line}")
            continue

        print(f"[data] {line}")

        if CLIENTS:
            msg = json.dumps(data)
            await asyncio.gather(*[c.send(msg) for c in list(CLIENTS)])


async def ws_handler(websocket, path):
    CLIENTS.add(websocket)
    print(f"[bridge] Browser connected  ({len(CLIENTS)} client(s))")
    try:
        await websocket.wait_closed()
    finally:
        CLIENTS.discard(websocket)
        print(f"[bridge] Browser disconnected ({len(CLIENTS)} client(s))")


async def main(port: str, baud: int, ws_port: int):
    import websockets
    async with websockets.serve(ws_handler, "localhost", ws_port):
        print(f"[bridge] WebSocket ready  : ws://localhost:{ws_port}")
        print(f"[bridge] Open dashboard.html in your browser — waiting for data…\n")
        await serial_reader(port, baud)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description="Grid Fault serial → WebSocket bridge")
    ap.add_argument("--port",    default="COM3",  help="Serial port (e.g. COM3 or /dev/ttyACM0)")
    ap.add_argument("--baud",    default=115200,   type=int)
    ap.add_argument("--ws-port", default=8765,     type=int)
    args = ap.parse_args()
    asyncio.run(main(args.port, args.baud, args.ws_port))
