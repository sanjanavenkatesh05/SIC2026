from matplotlib import pyplot as plt
from matplotlib import animation
import numpy as np
import board
import time
import adafruit_dht
 
dht = adafruit_dht.DHT11(board.D20)

fig=plt.figure()
ax=plt.axes(xlim=(0,30),ylim=(15,45))
max_points=30
line, =ax.plot(np.arange(max_points),
			np.ones(max_points)*np.nan,lw=1,c='blue',marker='d',ms=2)
def init():
	return line

def animate(i):
	try:
		temp=dht.temperature
		y=temp
	except RuntimeError:
		y=np.nan
		
	old_y=line.get_ydata()
	new_y=np.r_[old_y[1:],y]
	line.set_ydata(new_y)
	return line,
	
anim=animation.FuncAnimation(fig,animate,init_func=init,frames=200,interval=2000,blit=False)
plt.show()
