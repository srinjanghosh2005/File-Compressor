gcc := C:/msys64/ucrt64/bin/gcc.exe
flags := -Wall -I. -std=c23
ldflags :=

.PHONY: clean

all: zz

zz: zipzip.o
	$(gcc) $(flags) $^ -o $@ $(ldflags)

zipzip.o: zipzip.c
	$(gcc) $(flags) -c $^

clean:
	rm -f zz *.o