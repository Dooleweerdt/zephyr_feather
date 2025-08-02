import machine
import ppm_decoder
import time

p = machine.Pin(("gpio1",8), machine.Pin.IN)  # EXTI pin number - "5" on Adafruit Feather nRF52840
d = ppm_decoder.Decoder(p)

while True:
    for i in range(10):
        print("{:<30}".format("Channel {}: {}".format(i, d.get_channel_value(i))), end='\r' if i == 9 else '\n')
    print('\033[F' * 9, end='')  # Move cursor up 10 lines
    time.sleep(0.2)  # Sleep for 200ms second
