import psutil
from gpiozero import LED
from time import sleep
cpu_usage=0
print(psutil.cpu_stats())
print(psutil.getloadavg())
print(psutil.virtual_memory())
print(psutil.swap_memory())
print(psutil.disk_io_counters(perdisk=False,nowrap=True))
while cpu_usage<=2.0:
	cpu_usage=psutil.cpu_percent(interval=1)
led=LED(14)
led.on()
sleep(3)

