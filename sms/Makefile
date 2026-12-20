# Requires SDCC 4.2+ and devkitSMS (https://github.com/sverx/devkitSMS).
# Point SMSLIB at the devkitSMS/SMSlib directory.
SDCC ?= sdcc
MAKESMS ?= makesms
SMSLIB ?= ../devkitSMS/SMSlib
CRT0 ?= ../devkitSMS/crt0/crt0_sms.rel

TARGET = aqworlds

all: $(TARGET).sms

main.rel: main.c
	$(SDCC) -c -mz80 --peep-file $(SMSLIB)/src/peep-rules.txt -I$(SMSLIB)/src main.c

$(TARGET).ihx: main.rel
	$(SDCC) -o $(TARGET).ihx -mz80 --no-std-crt0 --data-loc 0xC000 $(CRT0) main.rel $(SMSLIB)/SMSlib.lib

$(TARGET).sms: $(TARGET).ihx
	$(MAKESMS) $(TARGET).ihx $(TARGET).sms

clean:
	rm -f main.rel main.lst main.asm $(TARGET).ihx $(TARGET).map $(TARGET).noi $(TARGET).sms

.PHONY: all clean
