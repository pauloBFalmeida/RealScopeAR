import asyncio
import websockets

import mss

import win32gui
import win32ui
from ctypes import windll

from PIL import Image
import numpy as np
import io 

ESP32_IP = "192.168.137.39"
ESP32_PORT = 81
SCREEN_WIDTH = 240
SCREEN_HEIGHT = 240
JPEG_QUALITY = 40 
TARGET_FPS = 20


hwnd = win32gui.FindWindow(None, 'Scope')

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

def capture_screen():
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


async def send_screen():
    uri = f"ws://{ESP32_IP}:{ESP32_PORT}"
    
    while True: 
        try:
            print(f"Connetting to ESP32: {uri}")
            async with websockets.connect(uri, ping_interval=None) as websocket:
                print("Connection Succes! sending Screen Image...")

                img = capture_screen()
                buffer = io.BytesIO()
                img.save(buffer, format="JPEG", quality=JPEG_QUALITY)
                jpeg_data = buffer.getvalue()

                await websocket.send(f"JPEG_FRAME_SIZE:{len(jpeg_data)}")
                await websocket.send(jpeg_data)
                await asyncio.sleep(1 / TARGET_FPS)

                # with mss.mss() as sct:
                #     monitor = sct.monitors[1]
                #     while True:
                #         sct_img = sct.grab(monitor)
                #         resized_img = Image.frombytes("RGB", sct_img.size, sct_img.bgra, "raw", "BGRX").resize((SCREEN_WIDTH, SCREEN_HEIGHT), Image.Resampling.LANCZOS)
                        
                #         buffer = io.BytesIO()
                #         resized_img.save(buffer, format="JPEG", quality=JPEG_QUALITY)
                #         jpeg_data = buffer.getvalue()

                #         await websocket.send(f"JPEG_FRAME_SIZE:{len(jpeg_data)}")
                #         await websocket.send(jpeg_data)
                #         await asyncio.sleep(1 / TARGET_FPS)

        except websockets.exceptions.ConnectionClosed as e:
            print(f"Connection Closed: {e}. Trying again...")
            await asyncio.sleep(2) 
        except Exception as e:
            print(f"Some error happen: {e}")
            await asyncio.sleep(2)

if __name__ == "__main__":
    asyncio.run(send_screen())