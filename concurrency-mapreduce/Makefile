CFLAGS += -O2 -Wall -Wextra
PROG = wordcount
OBJ = mapreduce.o


$(PROG): $(OBJ)


.PHONY: clean memcheck check debug sanitize

debug: CFLAGS += -O0 -g
debug: $(PROG)
sanitize: CFLAGS += -fsanitize=address
sanitize: $(PROG)
	./wordcount tests/5.in

memcheck: $(PROG)
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all ./wordcount tests/5.in

check: $(PROG)
	./test-mapreduce.sh
clean:
	rm -rf *.o $(PROG) $(TEST)
