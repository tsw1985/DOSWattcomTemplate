@echo off
rem UPLOAD.BAT - Copies the project from F:\MYAPP to C:\CODE\MYAPP,
rem builds it, and uploads MYAPP.EXE and DOS4GW.EXE to the FTP of
rem the Windows XP machine, to download them from the 486.
rem
rem Run it from F:  (F:\MYAPP\TOOLS\UPLOAD), never from the copy in
rem C:\CODE\MYAPP: that folder is deleted and copied again.
rem
rem NEW PROJECT: replace MYAPP / myapp in this file with the name of
rem the project (the same as PROGRAM in the MAKEFILE), and DOS with
rem the folder of the FTP where it must go.
rem
rem FTP:  192.168.1.162, user anonymous, folder Developer\DOS
rem       (in the XP machine: C:\Inetpub\ftproot\Developer\DOS,
rem        because C:\Inetpub\ftproot is the root of the FTP site)
rem
rem This script does not use SET on purpose: Windows 98 has very
rem little room for environment variables, and when it is full a SET
rem fails ("Out of environment space") and the variable stays empty.
rem To change the FTP machine or folder, change the lines that have
rem 192.168.1.162, Developer or DOS.

echo Starting to copy project ...
echo From: [ F:\MYAPP ]
echo To:   [ C:\code\myapp     ]
echo.

rem Keep the settings of the program (BIN\MYAPP.CFG): deleting the
rem folder would lose them. It waits in C:\code and goes back into BIN
rem after the build. (Add more lines like these for other files the
rem program saves next to its EXE.)
if exist C:\code\myapp\bin\myapp.cfg copy C:\code\myapp\bin\myapp.cfg C:\code\myapp.cfg > nul

rem Delete the old copy, so no old files stay behind
if exist C:\code\myapp\nul deltree /Y C:\code\myapp > nul

xcopy F:\myapp\*.* C:\code\myapp\ /E /R /Y /I
if errorlevel 1 goto copyerror
echo.
echo Copy DONE

c:
cd c:\code\myapp
wmake > error.log
if errorlevel 1 goto builderror
if not exist bin\myapp.exe goto builderror
echo Build DONE

rem --- Put the settings back ---
if exist C:\code\myapp.cfg copy C:\code\myapp.cfg bin\myapp.cfg > nul
if exist bin\myapp.cfg echo Settings kept: bin\myapp.cfg

rem --- Copy DOS4GW.EXE (it comes with Watcom) next to MYAPP.EXE ---
if exist %WATCOM%\BINW\DOS4GW.EXE copy %WATCOM%\BINW\DOS4GW.EXE bin > nul
if not exist bin\dos4gw.exe if exist C:\WATCOM\BINW\DOS4GW.EXE copy C:\WATCOM\BINW\DOS4GW.EXE bin > nul
if not exist bin\dos4gw.exe goto nodos4gw

rem --- Upload MYAPP.EXE and DOS4GW.EXE ---
rem The commands for ftp.exe are written to a file, one per line.
rem pwd and dir show in the log where the files went.
echo Uploading to ftp://192.168.1.162/Developer/DOS ...
echo user anonymous myapp> C:\code\myapp\upload.ftp
echo binary>> C:\code\myapp\upload.ftp
echo cd Developer>> C:\code\myapp\upload.ftp
echo cd DOS>> C:\code\myapp\upload.ftp
echo pwd>> C:\code\myapp\upload.ftp
echo put C:\code\myapp\bin\myapp.exe myapp.exe>> C:\code\myapp\upload.ftp
echo put C:\code\myapp\bin\dos4gw.exe dos4gw.exe>> C:\code\myapp\upload.ftp
echo dir>> C:\code\myapp\upload.ftp
echo bye>> C:\code\myapp\upload.ftp

ftp -n -s:C:\code\myapp\upload.ftp 192.168.1.162 > C:\code\myapp\ftp.log
del C:\code\myapp\upload.ftp
type C:\code\myapp\ftp.log
echo.
echo Upload finished. In the text above, pwd must say "/Developer/DOS"
echo and both files must show "226 Transfer complete".
echo The whole log is in C:\code\myapp\ftp.log
echo   530 = user or password not accepted (anonymous not allowed)
echo   550 = folder not found, or no permission to write in it
goto fin

:copyerror
echo.
echo ERROR: Can not copy all files.
goto fin

:builderror
echo.
echo ERROR: The build failed. Look at C:\code\myapp\error.log
type error.log
goto fin

:nodos4gw
echo.
echo ERROR: DOS4GW.EXE not found in %WATCOM%\BINW or C:\WATCOM\BINW
echo Copy it by hand to C:\code\myapp\bin and run the upload again.

:fin
