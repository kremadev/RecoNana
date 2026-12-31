CFLAGS=-O3 -march=native -Wall -Wextra
OUT=reconana
OBJS=main.o args.o
LDLIBS=-lm

.PHONY: run clean

$(OUT): $(OBJS)
	gcc $(LDLIBS) -o $@ $^ -no-pie

main.o: main.c args.h
	gcc -c $(CFLAGS) -o $@ $<

args.o: args.c args.h
	gcc -c $(CFLAGS) -o $@ $<

run: $(OUT)
	./$(OUT)

clean:
	rm -f $(OUT) $(OBJS)
