# LBYARCH_S30C_Sanchez-Arkin

https://github.com/user-attachments/assets/e5c9ee2c-a784-42f0-b38c-1db01bae61f3

Correctness check C vs x86 (2^20)
<img width="786" height="585" alt="Screenshot From 2026-12-04 23-47-57" src="https://github.com/user-attachments/assets/3ae4db28-7fd3-4d7b-9f5c-bcacd12928d6" />

Correctness check C vs x86 (2^24)
<img width="786" height="585" alt="Screenshot From 2026-12-04 23-48-26" src="https://github.com/user-attachments/assets/0c771d1c-f85e-4be5-b3d4-e05f18ec2c78" />


Correctness check C vs x86 (2^28)
<img width="780" height="658" alt="Screenshot From 2026-12-04 23-48-59" src="https://github.com/user-attachments/assets/a5b84512-6165-479e-9405-d0073aa195a9" />

command (Linux)
nasm -f elf64 -g -F dwarf vector_asm.asm -o vector_asm.o
gcc -O2 -Wall -Wextra -g -c vector_c.c -o vector_c.o
gcc -O2 -Wall -Wextra -g -c main.c -o main.o
gcc main.o vector_c.o vector_asm.o -lm -o saxpy_c_asm
