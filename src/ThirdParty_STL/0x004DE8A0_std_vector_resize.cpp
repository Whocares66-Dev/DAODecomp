#include <vector>
#include "Gff4/Template.h"

// The verified header's field-vector specialization has no destructor declaration.
// Keep the original by-value cleanup and exception frame without changing that class.
extern "C" {
void FUN_00A7B8F8();
void FUN_0046C760();
void FUN_004DE4E0();
void FUN_004DD990();
void _invalid_parameter_noinfo();
extern unsigned int DAT_00C15234;
}

// FUNCTION: 0x004DE8A0 std::vector<Gff4::Template>::resize
template<> __declspec(naked) void std::vector<Gff4::Template>::resize(size_type, Gff4::Template) {
    __asm {
        push -1
        push offset FUN_00A7B8F8
        mov eax, fs:[0]
        push eax
        sub esp, 8
        push ebx
        push ebp
        push esi
        push edi
        mov eax, DAT_00C15234
        xor eax, esp
        push eax
        lea eax, [esp+1ch]
        mov fs:[0], eax
        mov esi, ecx
        mov ecx, [esi+4]
        xor ebx, ebx
        cmp ecx, ebx
        mov [esp+24h], ebx
        jnz have_first
        xor eax, eax
        jmp have_size
    have_first:
        mov eax, [esi+8]
        sub eax, ecx
        sar eax, 5
    have_size:
        mov edi, [esp+2ch]
        cmp eax, edi
        jae shrinking
        cmp ecx, ebx
        jz insert_at_end
        mov ebx, [esi+8]
        sub ebx, ecx
        sar ebx, 5
    insert_at_end:
        mov ebp, [esi+8]
        cmp ecx, ebp
        jbe valid_end
        call _invalid_parameter_noinfo
    valid_end:
        lea eax, [esp+30h]
        push eax
        sub edi, ebx
        push edi
        push ebp
        push esi
        mov ecx, esi
        call FUN_004DE4E0
        jmp cleanup
    shrinking:
        cmp ecx, ebx
        jz cleanup
        mov ebp, [esi+8]
        mov eax, ebp
        sub eax, ecx
        sar eax, 5
        cmp edi, eax
        jae cleanup
        cmp ecx, ebp
        jbe valid_last
        call _invalid_parameter_noinfo
    valid_last:
        mov ebx, [esi+4]
        cmp ebx, [esi+8]
        jbe valid_first
        call _invalid_parameter_noinfo
    valid_first:
        shl edi, 5
        add edi, ebx
        cmp edi, [esi+8]
        mov [esp+18h], ebx
        ja invalid_range
        cmp edi, [esi+4]
        jae valid_range
    invalid_range:
        call _invalid_parameter_noinfo
    valid_range:
        push ebp
        push esi
        push edi
        push esi
        lea ecx, [esp+24h]
        push ecx
        mov ecx, esi
        call FUN_004DD990
    cleanup:
        lea ecx, [esp+40h]
        call FUN_0046C760
        mov ecx, [esp+1ch]
        mov fs:[0], ecx
        pop ecx
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 14h
        ret 24h
    }
}
void (std::vector<Gff4::Template>::*resizeTemplates)(unsigned int, Gff4::Template) = &std::vector<Gff4::Template>::resize;
