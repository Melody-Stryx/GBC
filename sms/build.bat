@echo off
setlocal
rem Run from this directory. Override these paths if devkitSMS is elsewhere.
if not defined SMSLIB set SMSLIB=..\devkitSMS\SMSlib
if not defined CRT0 set CRT0=..\devkitSMS\crt0\crt0_sms.rel

sdcc -c -mz80 --peep-file "%SMSLIB%\src\peep-rules.txt" -I"%SMSLIB%\src" main.c
if errorlevel 1 exit /b 1

sdcc -o aqworlds.ihx -mz80 --no-std-crt0 --data-loc 0xC000 "%CRT0%" main.rel "%SMSLIB%\SMSlib.lib"
if errorlevel 1 exit /b 1

makesms aqworlds.ihx aqworlds.sms
if errorlevel 1 exit /b 1

echo Built aqworlds.sms
