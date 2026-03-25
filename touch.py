#touch sensor
from gpiozero import Button
import time

sensor=Button(17)
while True:
	
	if sensor.is_pressed:
		print("touched")
		sleep(1)
	else:
		print("not touched")
	sleep(0.1)

