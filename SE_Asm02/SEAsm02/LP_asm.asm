.586P													
.MODEL FLAT, STDCALL									
includelib kernel32.lib									
includelib user32.lib

ExitProcess PROTO :DWORD								
MessageBoxA PROTO :DWORD, :DWORD, :DWORD, :DWORD		

.STACK 4096										

.CONST													

.DATA
	number1 dd 1
	number2 dd 5
	result dd ?
	
	str1 db "Результат сложения", 0
	str2 db "_ + _ = _", 0

.CODE

main PROC 
START :
	mov eax, number1
	add eax, number2
	add eax, 30h

	mov ebx, number1
	add ebx, 30h
	mov str2, bl

	mov ebx, number2
	add ebx, 30h
	mov str2 + 4, bl

	mov str2 + 8, al

	invoke MessageBoxA, 0, offset str2, offset str1, 0

	push 0											
	call ExitProcess								
main ENDP

end main