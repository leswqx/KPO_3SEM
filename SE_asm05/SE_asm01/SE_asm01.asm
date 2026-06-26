.586
.model flat, stdcall

ExitProcess PROTO : DWORD
.STACK 4096

.DATA
	array dd 10, -2, 4, 6, -33, 12, 8, -4, 1, 4
	array_size equ 10

.CODE

main PROC 
	push array_size
	push offset array
	call getmin
	
	push 0
	call ExitProcess
main ENDP     

getmin PROC
	push ebp
	mov ebp, esp
	push esi
	push ebx

	mov esi, [ebp + 8]
	mov ecx, [ebp + 12]

	mov eax, [esi]

	dec ecx
	jz getmin_end 
	
	add esi, 4 

compare_loop:
	mov edx, [esi]
	cmp edx, eax
	jge not_min    ; edx >= eax

	mov eax, edx

not_min: 
	add esi, 4
	loop compare_loop

getmin_end:
	pop ebx
	pop esi
	mov esp, ebp
	pop ebp
	ret 8
getmin endp

end main