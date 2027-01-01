@echo off
set UNIXROOT=C:
set PATH=C:\usr\bin;%PATH%
rem pack the game data into edgar.pak
pak.exe data gfx music sound font edgar.pak > pak.log 2>&1
pak.exe -test edgar.pak >> pak.log 2>&1
