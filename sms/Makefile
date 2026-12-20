# Requires SDCC and devkitSMS (https://github.com/sverx/devkitSMS).
# Set SMSLIB to the directory containing SMSlib.h, SMSlib.lib and crt0_sms.rel.
SDCC ?= sdcc
MAKESMS ?= makesms
SMSLIB ?= ../devkitSMS/SMSlib

TARGET = aqworlds
SOURCE = main.c

all: $(TARGET).sms

main.rel: $(SOURCE)
	$(SDCC) -c -mz80 --peep-file $(SMSLIB)/peep-rules.txt -I$(SMSLIB) $(SOURCE)

$(TARGET).ihx: main.rel
	$(SDCC) -o $(TARGET).ihx -mz80 --no-std-crt0 --data-loc 0xC000 $(SMSLIB)/crt0_sms.rel main.rel $(SMSLIB)/SMSlib.lib

$(TARGET).sms: $(TARGET).ihx
	$(MAKESMS) $(TARGET).ihx $(TARGET).sms

clean:
	rm -f main.rel main.lst main.asm $(TARGET).ihx $(TARGET).map $(TARGET).noi $(TARGET).sms

.PHONY: all clean
