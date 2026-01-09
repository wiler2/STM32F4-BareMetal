
the files (startup.c, linker_script.ld, main.c) in this direcotry contain legacy hand written code of both the startup file and the linker sscript for learning purposes without HAL or CMSIS, just defined pointers to memory locations to blink and LED!.

these file are good for learning to do it at least one time, but it better to use CMSIS for Baremetal.

compile the files with this command:

arm-none-eabi-gcc main.c startup.c -T linker_script.ld -o firmware.elf -mcpu=cortex-m4 -mthumb -nostartfiles --specs=nosys.specs -Wall

Note:you will get an error about a dummy not being used, it is safe to ignore it.

Note2: the files (LaucnhSTM32F4 and LoadELF) are just script for a program called renode (a simulator for the board and other boards as well) that i used to run the code, you don't need them if you not using renode!!.

Note3: the linker file in the linker directory in this repo is the offical linker script for the board that i will be using with the rest of the examples!.

you can find the offical repo of the files here
https://github.com/STMicroelectronics/STM32CubeF4



