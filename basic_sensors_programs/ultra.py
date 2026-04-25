from gpiozero import DistanceSensor
from time import sleep

sensor=DistanceSensor(echo=24,trigger=23)
print("Reading distance...press ctrl+c to stop")

try:
	while (True):
		cm=sensor.distance*100
		print("Distance is",cm)
		sleep(0.5)
except KeyboardInterrupt:
	print("measurement stopped by user")

