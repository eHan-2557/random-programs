.PHONY: bee flowers compile clean
.DELETE_ON_ERROR:

JC = javac
JFLAGS = -g -d ../bin

bee: compile
	@java -cp ../bin Bee $(ARGS)

flowers: compile
	@java -cp ../bin Flowers $(ARGS)

compile:
	@$(JC) $(JFLAGS) Bee.java Flowers.java Text.java Draw.java

clean:
	rm -rf ../bin/*.class
