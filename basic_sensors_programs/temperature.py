from time import sleep
import board
import adafruit_dht

dht_device=adafruit_dht.DHT11(board.D14)

print("Starting DHT sensor readings")

while True:
	try:
		temperature_c=dht_device.temperature
		humidity=dht_device.humidity
		
		print("temperature",temperature_c)
		print("\nhumidity",humidity)
		
	except:
		pass
	sleep(2.0)
