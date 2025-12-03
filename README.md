# RealScopeAR
Jogo de AR

# Scripts

## PC

### Enviar: Screen -> ESP32

Script em python, pode ser executador por ```python enviarImagemEsp.py -i "192.168.137.83" -w "Scope"```

Adaptado de [Esp32-screen-mirroring - V2](https://github.com/derdacavga/Esp32-screen-mirroring/tree/main/wireless_screen_share_project)

### Receber: Movement Tracking -> Mouse 

Script em python, executado por ```python mouseByMov.py -p "COM5" -b "115200"```

Adaptado de [Mouse_control_with_Python_Arduino_and_MPU6050](https://github.com/JRZ90/Mouse_control_with_Python_Arduino_and_MPU6050)

## Embarcados

### Receber: Screen -> ESP32

Adaptado de [Esp32-screen-mirroring - V2](https://github.com/derdacavga/Esp32-screen-mirroring/tree/main/wireless_screen_share_project)

### Enviar: Movement Tracking

Gyroscopio e Acelerometro com "Kalman Filter" adaptado de [Hand-gesture-control-using-Arduino-and-ESP32](https://github.com/Circuit-Digest/Hand-gesture-control-using-ESP32/blob/main/code/Gesture_Control_Device_code/Gesture_Control_Device_code.ino)

Bússula Magnética adaptado de [Adafruit HMC5883L Driver - Example](https://github.com/adafruit/Adafruit_HMC5883_Unified/blob/master/examples/magsensor/magsensor.ino)


# Assets

## Predios:
["Full Gameready City Buildings"](https://skfb.ly/p8Qzx) by abhayexe is licensed under [Creative Commons Attribution](http://creativecommons.org/licenses/by/4.0/).

Background:
["CASA City Logo"](https://skfb.ly/opnRT) by digitalurban is licensed under [Creative Commons Attribution](http://creativecommons.org/licenses/by/4.0/).

## Veículos:
["Nissan laurel c32"](https://skfb.ly/oOxPE) by EREMA_GEP is licensed under [Creative Commons Attribution](http://creativecommons.org/licenses/by/4.0/).



# Referências

## Godot Duas Janelas

Vídeo de explicação sobre renderizar múltiplas cameras [youtube](https://www.youtube.com/watch?v=Ln4E_2ZLLL4)

Explicação de como utilizar e ajustar as múltiplas janelas [readme do git](https://github.com/geegaz/Multiple-Windows-tutorial?tab=readme-ov-file#introduction)