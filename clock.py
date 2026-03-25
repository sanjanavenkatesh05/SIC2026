import tm1637
from time import sleep
from datetime import datetime

display=tm1637.TM1637(clk=4,dio=5)
display.brightness(2)

print("Starting clock. press ctrl c to exit")

try:
	while True:
		now=datetime.now()
		hour=now.hour
		minute=now.minute

		display.numbers(hour,minute,colon=True)
		sleep(1)
		display.numbers(hour,minute,colon=False)
		sleep(1)

except KeyboardInterrupt:
	display.write([0,0,0,0])
