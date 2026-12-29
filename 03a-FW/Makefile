#####################################################################

##############
# Programmer #
##############

PRGMR_FLAG =serialupdi
PRGMR_PORT =/dev/ttyUSB0
PRGMR_BAUDRATE =115200
PRGMR_PN =t402

#########
# Fuses #
#########

MCU_FUSES  =
#MCU_FUSES +=-U wdtcfg:w:...:m
#MCU_FUSES +=-U bodcfg:w:...:m
MCU_FUSES +=-U osccfg:w:01:m
#MCU_FUSES +=-U tcd0cfg:w:...:m
#MCU_FUSES +=-U syscfg0:w:...:m
#MCU_FUSES +=-U syscfg1:w:...:m
#MCU_FUSES +=-U append:w:...:m
#MCU_FUSES +=-U bootend:w:...:m

#############
# Toolchain #
#############

TOOLCHAIN =avr-

CC     =$(TOOLCHAIN)gcc
OBJCPY =$(TOOLCHAIN)objcopy

#########
# Flags #
#########

#CFLAGS  =-Os
CFLAGS  =-O0
CFLAGS +=-Wall
CFLAGS +=-g
CFLAGS +=-mmcu=attiny402
IFLAGS  =-I/usr/avr/include/ -I./headers

################
# Source files #
################

SRC=$(wildcard src/*.c)

################
# Source files #
################

OBJS=$(SRC:.c=.o)

##########
# Ouputs #
##########

EXE =melody_player
 
#####################################################################

.PHONY: debug fuses upload version
 
build/$(EXE): $(OBJS)
	@if [ ! -d "build" ]; then mkdir build; fi
	@#$(CC) $(CFLAGS) $(IFLAGS) -o $@.elf $^
	$(CC) $(CFLAGS) -o $@.elf $^
	@#$(CC) $(CFLAGS) -Wl,--defsym,__DATA_REGION_LENGTH__=256 -o $@.elf $^
	$(OBJCPY) -O ihex -j .text -j .data $@.elf $@.hex
	@rm $@.elf
 
#########################################################################

## Inference rule
%.o: %.c
	$(CC) $(CFLAGS) $(IFLAGS) -o $@ -c $<

#####################################################################

fuses:
	avrdude -c $(PRGMR_FLAG) -p $(PRGMR_PN) \
                -P $(PRGMR_PORT) -b $(PRGMR_BAUDRATE) \
                $(MCU_FUSES)

#####################################################################

upload: build/$(EXE)
	avrdude -c $(PRGMR_FLAG) -p $(PRGMR_PN) \
                -P $(PRGMR_PORT) -b $(PRGMR_BAUDRATE) \
                -U flash:w:$<:i

version:
	$(CC) --version

#####################################################################

clean:
	rm -fr build/*.{elf,hex} $(OBJS)

mrproper:
	rm -fr build $(OBJS)
