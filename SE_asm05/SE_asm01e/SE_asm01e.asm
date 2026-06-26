.586
.MODEL FLAT, STDCALL

includelib libucrt.lib
includelib kernel32.lib
includelib "..\Debug\SE_asm01d.lib"

ExitProcess         PROTO : DWORD
system              PROTO C : DWORD
GetStdHandle        PROTO : DWORD
WriteConsoleA       PROTO : DWORD, : DWORD, : DWORD, : DWORD, : DWORD
SetConsoleTitleA    PROTO : DWORD
SetConsoleOutputCP  PROTO : DWORD
SetConsoleCP        PROTO : DWORD

EXTRN getmin : PROC
EXTRN getmax : PROC
EXTRN get_pause : PROC

.STACK 4096

.CONST
endl        equ 0ah
str_endl    byte endl, 0
str_pause   db 'pause', 0

.DATA
Array           SDWORD  -5, 5, 23, -1, 25, 9, -4, 22, 9, 0 
consoleTitle    BYTE    'Calculator', 0
text            BYTE    "Result : getmax + getmin = ", 0
string          BYTE    40 dup(0)
min_string      BYTE    "Minimum value = ", 0
min_str         BYTE    40 dup(0)
max_string      BYTE    "Maximum value = ", 0
max_str         BYTE    40 dup(0)

min             SDWORD  ?
max             SDWORD  ?
result          SDWORD  ?
consolehandle   DWORD   0

.CODE

int_to_char PROC uses eax ebx ecx edx edi esi,
                    pstr        : DWORD, 
                    intfield    : SDWORD 

    mov edi, pstr
    mov eax, intfield
    xor esi, esi        ; счетчик цифр
    mov ebx, 10
    
    ; Проверка на ноль
    test eax, eax
    jnz not_zero
    mov byte ptr [edi], '0'
    mov byte ptr [edi+1], 0
    jmp done

not_zero:
    ; Проверка знака
    test eax, eax
    jns positive
    neg eax
    mov byte ptr [edi], '-'
    inc edi

positive:
    ; Извлечение цифр
convert_loop:
    xor edx, edx
    div ebx
    add dl, '0'
    push dx
    inc esi
    test eax, eax
    jnz convert_loop

    ; Запись цифр в строку
    mov ecx, esi
write_loop:
    pop ax
    mov [edi], al
    inc edi
    loop write_loop
    
    mov byte ptr [edi], 0

done:
    ret
int_to_char ENDP

; Процедура вывода в консоль
printConsole PROC uses ebx ecx edx edi esi,
                    pstr    : DWORD,
                    ptitle  : DWORD

    ; Установка заголовка консоли
    INVOKE SetConsoleTitleA, ptitle
    
    ; Получение handle консоли
    INVOKE GetStdHandle, -11
    mov consolehandle, eax
    
    ; Подсчет длины строки
    mov esi, pstr
    mov edi, 0
count_length:
    cmp byte ptr [esi + edi], 0
    je end_count
    inc edi
    jmp count_length
    
end_count:
    ; Вывод строки
    INVOKE WriteConsoleA, consolehandle, pstr, edi, 0, 0
    ret
printConsole ENDP

; Главная процедура
main PROC
    ; Установка кодовой страницы
    INVOKE SetConsoleOutputCP, 1251
    INVOKE SetConsoleCP, 1251
    
    ; Вызов getmin
    push LENGTHOF Array
    push OFFSET Array
    call getmin
    add esp, 8
    mov min, eax
    
    ; Вывод минимального значения
    INVOKE int_to_char, OFFSET min_str, min
    INVOKE printConsole, OFFSET min_string, OFFSET consoleTitle
    INVOKE printConsole, OFFSET min_str, OFFSET consoleTitle
    INVOKE printConsole, OFFSET str_endl, OFFSET consoleTitle
    
    ; Вызов getmax
    push LENGTHOF Array
    push OFFSET Array
    call getmax
    add esp, 8
    mov max, eax
    
    ; Вывод максимального значения
    INVOKE int_to_char, OFFSET max_str, max
    INVOKE printConsole, OFFSET max_string, OFFSET consoleTitle
    INVOKE printConsole, OFFSET max_str, OFFSET consoleTitle
    INVOKE printConsole, OFFSET str_endl, OFFSET consoleTitle
    
    ; Вычисление и вывод суммы
    mov eax, max
    add eax, min
    mov result, eax
    
    INVOKE int_to_char, OFFSET string, result
    INVOKE printConsole, OFFSET text, OFFSET consoleTitle
    INVOKE printConsole, OFFSET string, OFFSET consoleTitle
    INVOKE printConsole, OFFSET str_endl, OFFSET consoleTitle
    
    call get_pause
    push 0
    call ExitProcess

main ENDP

END main