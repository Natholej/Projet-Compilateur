CC = gcc
CFLAGS = -g -fcommon

all: corec

corec: corecC.c corec.tab.o lex.yy.o lib.o
	${CC} -o $@ $^

corec.tab.o: corec.tab.c lib.h
	${CC} ${CFLAGS} -c $< -o $@

corec.tab.c corec.tab.h: corec.y
	bison -d $<

lex.yy.o: lex.yy.c
	${CC} ${CFLAGS} -c $< -o $@

lex.yy.c: corec.l corec.tab.h
	flex $<

lib.o: CFLAGS += -Wall -Wextra
lib.o: lib.c lib.h
	${CC} ${CFLAGS} -c lib.c -o $@

clean:
	rm -f corec *.tar.xz *.o corec.tab.c corec.tab.h lex.yy.c corec.asm *~

tar:
	tar -zcvzf WEISS.tar.xz *.c *.l *.y *.h *.pdf Makefile test
