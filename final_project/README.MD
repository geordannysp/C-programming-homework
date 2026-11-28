

Student Name : Geordanny
Student ID   : 00348504

sources:
	-  https://www.youtube.com/watch?v=p6hJRT4r7N0
	-  https://www.youtube.com/watch?v=hg-sGv6C-uQ
	-  https://www.youtube.com/watch?v=sU0XQ3jSsu8
	-  https://www.youtube.com/watch?v=xef-jecZPPw
	-  https://stackoverflow.com/questions/276827/string-padding-in-c
	-  https://stackoverflow.com/questions/62812996/fixing-tabulation-in-c-programming
	-  https://stackoverflow.com/questions/70043572/removing-elements-from-array-in-c
	-  https://www.onlinegdb.com/

The biggest chanlleges I faced on this project were and are:
	- Making a decent CLI. It has some complexity and is very time consuming.
	- I went a segmentation fault error when display the ID. I had to use online gdb to get it fix.
	- Making the loop was fairly difficult. I know there might be better ways of handling this.
	- Error handling. I didn't check any of the calloc calls, the program can perfectly just crash once the heap is full.
	
	
I took some inparation on the convention of Flask (Python library)	
```python
from flask import Flask

app = Flask(__name__) # This part here

@app.route("/")
def hello_world():
    return "<p>Hello, World!</p>"
```


