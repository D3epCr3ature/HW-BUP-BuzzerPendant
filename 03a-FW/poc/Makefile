#####################################################################

#############
# Toolchain #
#############
TOOLCHAIN=msp430-elf

#############
# Utilities #
#############
CC=$(TOOLCHAIN)-gcc

#########
# Flags #
#########
CFLAGS=-Os -Wall -g -mmcu=msp430f5529
IFLAGS=-I/opt/ti/msp430-gcc-9.3.1.11_linux64/include

################
# Object files #
################
PROGRAM=melody_player
OBJS=$(PROGRAM).o

##########
# Ouputs #
##########
EXE=$(PROGRAM).elf
 
#####################################################################

.PHONY: prog version
 
build/$(EXE): $(OBJS)
	@if [ ! -d "build" ]; then mkdir build; fi
	$(CC) $(CFLAGS) -o $@ $(OBJS)
 
#####################################################################

%.o: %.c melodies.h
	$(CC) $(CFLAGS) $(IFLAGS) -o $@ -c $<

#####################################################################

prog: build/$(EXE)
	sudo mspdebug rf2500 "prog $<"

version:
	$(CC) --version

#####################################################################

clean:
	rm -fr build/*.elf *.o

mrproper:
	rm -fr build *.o
