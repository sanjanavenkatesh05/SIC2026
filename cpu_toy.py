from gpiozero import LED
import psutil as p
from time import sleep 
from datetime import datetime

led1=LED(14)
led2=LED(15)

file=open("log.txt","w")

while True:
	cpu_usage=p.cpu_percent(interval=1, percpu=True)
	cpu_usage_mean=sum([i/len(cpu_usage) for i in cpu_usage])
	cpu_usage_mean=round(cpu_usage_mean,3)
	print(f"cpu usage(%) :{cpu_usage_mean}%")
	if(15> cpu_usage_mean>10):
		led1.on()
		led2.off()
	elif cpu_usage_mean >=15:
		led2.on()
		led1.on()
	else:
		led1.off()
		led2.off()
	data=f"{datetime.now().strftime('%Y/%m/%d %HH %MM %SS')}"
	file.write(data)
	sleep(1)
file.close()
