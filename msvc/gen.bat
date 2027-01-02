@echo off
rem Aoi32.vcproj is generated from ..\src every time.
rem Do not edit Aoi32.vcproj by hand; add or remove files in ..\src only.
setlocal
cd /d "%~dp0"
(
type vcproj_head.txt
for %%f in ("..\src\*.cpp") do echo 		^<File RelativePath="..\src\%%~nxf" /^>
for %%f in ("..\src\*.c") do echo 		^<File RelativePath="..\src\%%~nxf" /^>
type vcproj_mid.txt
for %%f in ("..\src\*.h") do echo 		^<File RelativePath="..\src\%%~nxf" /^>
type vcproj_mid2.txt
for %%f in ("..\src\*.rc") do echo 		^<File RelativePath="..\src\%%~nxf" /^>
type vcproj_tail.txt
) > Aoi32.vcproj
echo Generated Aoi32.vcproj
echo Open Aoi32.sln manually.
endlocal
