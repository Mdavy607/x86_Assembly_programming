ECHO OFF 
cls
echo Montando o arquivo "Bootloader"
nasm.exe -f bin bootloader.asm -o Binary/bootloader.bin
echo Montando o arquivo "Kernel"
nasm -f bin kernel.asm -o Binary/kernel.bin
pause