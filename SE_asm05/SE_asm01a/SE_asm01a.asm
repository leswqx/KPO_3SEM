.586
.model flat, stdcall

getmin PROTO : DWORD, : DWORD
getmax PROTO : DWORD, : DWORD

.code

getmin PROC arr_ptr : DWORD, arr_size : DWORD
	mov esi, arr_ptr
	mov ecx, arr_size
	mov eax, [esi]

	dec ecx
	jz getmin_end  ; 1 элемент
	add esi, 4

getmin_loop:
	mov ebx, [esi]
	cmp ebx, eax
	jge next_min  ;EBX >= EAX
	mov eax, ebx

next_min:
	add esi, 4
	loop getmin_loop

getmin_end:
	ret

getmin ENDP

getmax PROC arr_ptr : DWORD, arr_size : DWORD
	mov esi, arr_ptr
	mov ecx, arr_size
	mov eax, [esi]

	dec ecx
	jz getmax_end 
	add esi, 4

getmax_loop:
	mov ebx, [esi]
	cmp ebx, eax
	jle next_max    ; <=
	mov eax, ebx

next_max:
	add esi, 4
	loop getmax_loop

getmax_end:
	ret

getmax ENDP

end