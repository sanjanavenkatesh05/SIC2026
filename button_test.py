from gpiozero import Button
from time import sleep

button1 = Button(16)
button2= Button(18)

while(True):
	if button1.is_pressed:
		print("Button1 is pressed!")
	elif button2.is_pressed:
		print("Button2 is pressed!")
