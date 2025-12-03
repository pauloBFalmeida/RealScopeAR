import pyautogui as pag
import serial
import win32com.client as comclt

import tkinter as tk
import threading

import argparse

def parse_args():
    parser = argparse.ArgumentParser(
        description="Micro-Controller move mouse via serial")
    parser.add_argument(
        "-p", "--port",
        default="COM3",
        help="port name (ex: \"COM3\")")
    parser.add_argument(
        "-b", "--baud",
        default="9600",
        help="Baud rate (ex: \"9600\")")
    return parser.parse_args()

def GUI_create(root):
    root.title("Serial Reader")
    global textValues
    textValues = tk.StringVar(value="Waiting...")
    label = tk.Label(root, textvariable=textValues, font=('Arial', 20))
    label.pack(padx=40, pady=20)

def read_serial(PORT : str, BAUD : int):
    arduino = serial.Serial(PORT, BAUD) # Escuchamos en el puerto COM en el que esta el arduino a 9600 baudios.
    global textValues

    # Este bloque de codigo recibe una cadena de caracteres que es enviada por el arduino y
    # la procesa hasta dejar en limpio solo el valor que nos interesa.
    while (True):
        while (arduino.inWaiting()==0):
            pass
        text = arduino.readline()
        lines = text.splitlines()
        firstLine = str(lines[0])
        firstLine = firstLine.replace("b","")
        firstLine = firstLine.replace("'","")
        # process
        values = firstLine.split(',')
        (gyroX, gyroY, magX, magY, clickValue, reloadValue, zoomAmount) = values
        valuesStr = "Gyro.x="+gyroX + " Gyro.y="+gyroY
        valuesStr +=" Mag.x="+magX + " Mag.y="+magY
        valuesStr +=" click="+clickValue + " reload="+reloadValue
        valuesStr +=" zoomAmount="+zoomAmount
        textValues.set(valuesStr)

    #     print(valor)

    # #----------------------------------------Eje Z del MPU6050.
    #     # Si se recibe un "80" desde el arduino, se ejecuta el siguiente bloque de código
    #     # que simula la pulsacion de una tecla.
    #     if e == 80:
    #         wsh= comclt.Dispatch("WScript.Shell")
    #         wsh.SendKeys("a") # Tecla que se simula.

    #     elif e == 70:
    #         wsh= comclt.Dispatch("WScript.Shell")
    #         wsh.SendKeys("b")

    # #----------------------------------------Eje Y del MPU6050.
    #     if e == 50: #Arriba.
    #         pag.move(0, 10) # Cantidad de pixeles que se mueve el cursor del mouse.

    #     elif e == 40: #Abajo.
    #         pag.move(0, -10)
        
    # #----------------------------------------Eje X del MPU6050.
    #     if e == 10: #Derecha.
    #         pag.move(10, 0)

    #     elif e == 20: #Izquierda.
    #         pag.move(-10, 0)

    #     e = 0



if __name__ == "__main__":
    args = parse_args()
    PORT = args.port
    BAUD = int(args.baud)

    # -- Serial handle --
    threading.Thread(target=read_serial, args=(PORT, BAUD), daemon=True).start()

    # -- GUI --
    root = tk.Tk()
    GUI_create(root)
    # Loop
    root.mainloop()

