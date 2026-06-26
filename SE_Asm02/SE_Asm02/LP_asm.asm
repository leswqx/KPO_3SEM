.586
.model flat, stdcall

includelib kernel32.lib
includelib user32.lib

ExitProcess PROTO : DWORD
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD

.stack 4096

.const
.data

title_msg db "Результаты для массива", 0
sum_msg db "Сумма элементов: ", 0
str2 BYTE "true", 0
str3 BYTE "false", 0

myBytes BYTE 10h, 20h, 30h, 40h
myWords WORD 8Ah, 3Bh, 5Fh, 99h
myDoubles DWORD 1, 2, 3, 4, 5, 6
myPointer DWORD myDoubles

arr DWORD 1, 2, 3, 4, 5, 6, 7

.code

main PROC

mov ESI, OFFSET myBytes
mov AH, [ESI]
mov AL, [ESI + 3]

mov ECX, 7
mov ESI, 0 
mov EAX, 0

CYCLE:
    add EAX, arr[ESI * 4]
    inc ESI
    loop CYCLE
mov sum_msg + 17, al

mov ESI, 0 
mov EBX, 1

CHECKZERO:
    cmp arr[ESI * 4], 0
    jne not_zero
    mov EBX, 0
not_zero:
    inc ESI
    loop CHECKZERO

    INVOKE MessageBoxA, 0, OFFSET sum_msg, OFFSET title_msg, 0

   

ENDPROGRAM:
    push 0
    call ExitProcess

main ENDP
end main