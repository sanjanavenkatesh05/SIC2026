from gpiozero import LED, TonalBuzzer , Button
from time import sleep
from signal import pause

led=LED(17)
buzzer=TonalBuzzer(27)
button=Button(22)

try:
	while True:
		if button.is_pressed:
			led.on()
			buzzer.play("C4")
			sleep(0.5)
			buzzer.play("D4")
			sleep(0.5)
			buzzer.play("E4")
			sleep(0.5)
			buzzer.play("F4")
			sleep(0.5)
			buzzer.play("G4")
			sleep(0.5)
			buzzer.play("A4")
			sleep(0.5)
			buzzer.play("B4")
			sleep(0.5)
			buzzer.play("C5")
			sleep(0.5)
		else:
			led.off()
			buzzer.stop()
		sleep(0.05)
except KeyboardInterrupt:
	led.off()
	buzzer.off()
	print("ehh")
