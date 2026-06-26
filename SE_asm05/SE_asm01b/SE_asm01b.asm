.586
.model flat, stdcall
includelib kernel32.lib
includelib ucrt.lib
includelib "D:\COURSE_2\3_SEM\KPO\labs\SE_asm05\Debug\SE_asm01a.lib"

ExitProcess PROTO : DWORD
GetStdHandle PROTO : DWORD
WriteConsoleA PROTO : DWORD, : DWORD, : DWORD, : DWORD, : DWORD
SetConsoleTitleA PROTO : DWORD

system PROTO C : DWORD

getmin PROTO : DWORD, : DWORD
getmax PROTO : DWORD, : DWORD

printConsole PROTO : DWORD, : DWORD
int_to_char PROTO : DWORD, : DWORD

.data

	array dd -5, 5, 23, -1, 25, 8, -4, 22, 9, 0

	consoleTitle BYTE 'SE_asm01b - Calculator', 0
	result_msg BYTE "getmax + getmin = ", 0 
	str_pause db 'pause', 0
	newline db 13, 10, 0  

	result_str BYTE 40 dup(0)
	min_value SDWORD ? 
    max_value SDWORD ?
	sum_result SDWORD ?  
	console_handle DWORD 0 

.code

main PROC
	Invoke getmin, offset array, lengthof array
	mov min_value, eax

	Invoke getmax, offset array, lengthof array
	mov max_value, eax

	mov eax, max_value
	add eax, min_value
	mov sum_result, eax

	Invoke int_to_char, offset result_str, sum_result

	Invoke printConsole, offset result_msg, offset consoleTitle    ; "getmax + getmin = "
    Invoke printConsole, offset result_str, offset consoleTitle    ; ÷èñëî
    Invoke printConsole, offset newline, offset consoleTitle       ; ïåðåâîä ñòðîêè

    ; ÏÀÓÇÀ È ÇÀÂÅÐØÅÍÈÅ
    Invoke system, offset str_pause

	push 0
	call ExitProcess
main ENDP

int_to_char PROC uses eax ebx ecx edx esi edi, pstr : DWORD, intfield : DWORD

	mov edi, pstr
	mov eax, intfield

	test eax, eax
	jnz not_zero      ; åñëè íå íîëü

    mov byte ptr [edi], '0'
    mov byte ptr [edi+1], 0
    jmp done

not_zero:
	test eax, eax
	jns positive     ; > 0

	neg eax
	mov byte ptr [edi], '-'
	inc edi

positive:
	mov ebx, 10
	xor ecx, ecx

divide_loop:
	xor edx, edx
	div ebx
	add dl, '0'
	push dx
	inc ecx
	test eax, eax
	jnz divide_loop      ;!= 0

write_loop:
	pop ax
	mov [edi], al
	inc edi
	loop write_loop

	mov byte ptr [edi], 0

done:
	ret
int_to_char ENDP

printConsole PROC uses esi edi, pstr:DWORD, ptitle:DWORD
    
    push ptitle
    call SetConsoleTitleA
    
    push -11
    call GetStdHandle
    mov console_handle, eax
    mov esi, pstr
    mov edi, 0

count_length:
    cmp byte ptr [esi + edi], 0
    je end_count
    inc edi
    jmp count_length
    
end_count:
    push 0
    push 0
    push edi
    push pstr
    push console_handle
    call WriteConsoleA
    
    ret
printConsole ENDP

END main