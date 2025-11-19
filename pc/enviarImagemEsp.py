import asyncio
import websockets

import argparse

import win32gui
import win32ui
from ctypes import windll

from PIL import Image
import numpy as np
import io 

# ---------- Configs ----------
ESP32_PORT = 81
SCREEN_WIDTH = 240
SCREEN_HEIGHT = 240
JPEG_QUALITY = 50
TARGET_FPS = 20
# --------------------

def setup_screen_capture(window_name):
    global hwnd, saveDC, saveBitMap
    hwnd = win32gui.FindWindow(None, window_name)

    # Uncomment the following line if you use a high DPI display or >100% scaling size
    # windll.user32.SetProcessDPIAware()

    left, top, right, bot = win32gui.GetClientRect(hwnd)
    w = right - left
    h = bot - top

    hwndDC = win32gui.GetWindowDC(hwnd)
    mfcDC  = win32ui.CreateDCFromHandle(hwndDC)
    saveDC = mfcDC.CreateCompatibleDC()

    saveBitMap = win32ui.CreateBitmap()
    saveBitMap.CreateCompatibleBitmap(mfcDC, w, h)

    saveDC.SelectObject(saveBitMap)

def capture_screen() -> Image:
    # grab screen
    result = windll.user32.PrintWindow(hwnd, saveDC.GetSafeHdc(), 3)

    bmpinfo = saveBitMap.GetInfo()
    bmpstr = saveBitMap.GetBitmapBits(True)

    im = Image.frombuffer(
        'RGB',
        (SCREEN_WIDTH, SCREEN_HEIGHT),
        bmpstr, 'raw', 'BGRX', 0, 1)

    # win32gui.DeleteObject(saveBitMap.GetHandle())
    # saveDC.DeleteDC()
    # mfcDC.DeleteDC()
    # win32gui.ReleaseDC(hwnd, hwndDC)

    if result != 1:
        #PrintWindow Failed
        print("Screen capture failed ", result)
    
    return im

async def sender(websocket):
    """Intern Loop: send screen frames while the socket is open."""
    while True:
        img = capture_screen()
        buf = io.BytesIO()
        img.save(buf, format="JPEG", quality=JPEG_QUALITY)
        jpeg_data = buf.getvalue()

        await websocket.send(f"JPEG_FRAME_SIZE:{len(jpeg_data)}")
        await websocket.send(jpeg_data)
        await asyncio.sleep(1 / TARGET_FPS)

def parse_args():
    parser = argparse.ArgumentParser(
        description="Screen Stream for ESP32 via WebSocket")
    parser.add_argument(
        "-i", "--esp_ip",
        default="192.168.137.39",
        help="ESP IP (ex: \"192.168.0.1\")")
    parser.add_argument(
        "-w", "--win_name",
        default="Scope",
        help="Window Name (ex: \"Scope\")")
    return parser.parse_args()

async def main():
    args = parse_args()
    ESP32_IP = args.esp_ip
    WINDOW_NAME = args.win_name

    setup_screen_capture(WINDOW_NAME)

    URI = f"ws://{ESP32_IP}:{ESP32_PORT}"

    while True:
        try:
            print("Connecting to ESP32 …")
            async with websockets.connect(URI, ping_interval=None) as ws:
                print("Connection Succes! starting stream...")
                # keep sending images to esp32
                await sender(ws)

        except (websockets.ConnectionClosed, OSError) as e:
            print(f"Connection lost ({e})  – retrying in 2s ...")
            await asyncio.sleep(2)
        except Exception as e:
            print(f"Unexpected error: {e}")
            await asyncio.sleep(2)



if __name__ == "__main__":
    asyncio.run(main())