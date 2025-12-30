OBJ:= $(patsubst %.c, %.o, $(wildcard *.c))
Inverted_Search.exe: $(OBJ)
	gcc -o $@ $^  
clean:
	rm *.o *.exe