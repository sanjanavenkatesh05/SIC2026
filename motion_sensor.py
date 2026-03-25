from gpiozero import MotionSensor
import time

pir=MotionSensor(4)
print("Waiting for PIR to settle")
pir.wait_for_no_motion()
try:
	
	while True:
		print("Ready")
		pir.wait_for_motion()
		print("motion detected")
		time.sleep(0.5)
except KeyboardInterrupt:
	print("stopped by user")

