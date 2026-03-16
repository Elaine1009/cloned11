CFLAGS = -std=c99 -g -Wall -Wshadow --pedantic -Wvla -Werror

GCC    = gcc $(CFLAGS)
EXEC   = hw11
OBJS   = hw11.o huffman.o

VALGRIND = valgrind --tool=memcheck --leak-check=yes --verbose

$(EXEC): $(OBJS) huffman.h
	$(GCC) $(OBJS) -o $(EXEC)

testall: test1 test2 test3 test4 test5

test1: $(EXEC)
	./$(EXEC) testcases/basic     sort1 huffmanC1 header1
	diff -w sort1     expected/basic_sorted
	diff -w huffmanC1 expected/basic_huffman
	diff -w header1   expected/basic_header

test2: $(EXEC)
	./$(EXEC) testcases/gophers   sort2 huffmanC2 header2
	diff -w sort2     expected/gophers_sorted
	diff -w huffmanC2 expected/gophers_huffman
	diff -w header2   expected/gophers_header

test3: $(EXEC)
	./$(EXEC) testcases/para      sort3 huffmanC3 header3
	diff -w sort3     expected/para_sorted
	diff -w huffmanC3 expected/para_huffman
	diff -w header3   expected/para_header

test4: $(EXEC)
	./$(EXEC) testcases/prideandprejudice sort4 huffmanC4 header4
	diff -w sort4     expected/prideandprejudice_sorted
	diff -w huffmanC4 expected/prideandprejudice_huffman
	diff -w header4   expected/prideandprejudice_header

test5: $(EXEC)
	./$(EXEC) testcases/woods     sort5 huffmanC5 header5
	diff -w sort5     expected/woods_sorted
	diff -w huffmanC5 expected/woods_huffman
	diff -w header5   expected/woods_header

memory: $(EXEC)
	$(VALGRIND) --log-file=log1 ./$(EXEC) testcases/basic     sort1 huffmanC1 header1
	$(VALGRIND) --log-file=log2 ./$(EXEC) testcases/gophers   sort2 huffmanC2 header2
	$(VALGRIND) --log-file=log3 ./$(EXEC) testcases/para      sort3 huffmanC3 header3
	$(VALGRIND) --log-file=log4 ./$(EXEC) testcases/prideandprejudice sort4 huffmanC4 header4
	$(VALGRIND) --log-file=log5 ./$(EXEC) testcases/woods     sort5 huffmanC5 header5

%.o: %.c
	$(GCC) -c $<

clean:
	/bin/rm -f *.o
	/bin/rm -f $(EXEC)
	/bin/rm -f sort? huffmanC? header? log?
