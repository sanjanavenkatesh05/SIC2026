from gpiozero import MCP3008
from time import sleep

pot1=MCP3008(7)

while True:
	print(pot1.value*100)
	sleep(1)
