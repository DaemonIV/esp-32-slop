import getpixelcolor
import time
import serial

esp32 = serial.Serial('COM4', 115200, timeout=1)

time.sleep(2)
x = 0
y = 0

width = 1920

height = 1080


while True:

    colour = getpixelcolor.average(x, y, width, height)

    r = str(colour[0])

    g = str(colour[1])

    b = str(colour[2])

    print(f"R={r}, G={g}, B={b}")


    esp32.write(f"{r},{g},{b}\n".encode("utf-8"))

