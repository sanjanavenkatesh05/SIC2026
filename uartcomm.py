import serial 
import time
ser=serial.Serial('/dev/serial0',baudrate=115200,timeout=1)
try:
	while True:
		message="hello from esp32 to raspberrypi\n"
		ser.write(message.encode('utf-8'))
		print("sent",message.strip())
		time.sleep()
except KeyboardInterrupt:
	print("stopped by user")
finally:
	ser.close()
	print("serial port closed")
