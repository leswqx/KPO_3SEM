.586
.model flat, stdcall
includelib kernel32.lib
ExitProcess PROTO :DWORD


.data

	include ..\Deserializer\data.asm
	
	checkNumber dd 0
	checkString db 128 dup(0)

.code

main PROC

	mov eax, myNumber
	mov checkNumber, eax

	mov esi, offset myString
	mov edi, offset checkString
	mov ecx, strLength	
	cld

	rep movsb


	push 0
	call ExitProcess
main ENDP
end main