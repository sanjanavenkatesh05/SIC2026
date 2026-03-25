f=open("test.txt",'w')
for i in range(1,7):
	data=f"Line{i}\n"
	f.write(data)
f.close()
f=open("test.txt","r")
lines=f.readlines()
for i in lines:
	print(i)
f.close()
f=open("test.txt",'a')
f.write("hello world")
f.close()
f=open("test.txt","r")
data=f.read()
print(data)
f.close()
