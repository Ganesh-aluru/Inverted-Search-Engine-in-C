var := $(patsubst %.c, %.o,$(wildcard *.c))
calc.exe : $(var)
	gcc -o Invert_search $(var)
clean :
	rm *.o *.exe