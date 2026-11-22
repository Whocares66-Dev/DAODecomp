#include <vector>
#include "Elem16.h"  // verified class header (tools/adopt.py)
// FUNCTION: 0x00822AD0 std::_Uninit_copy<Elem16*,Elem16*>
template<> __declspec(naked) Elem16* std::_Uninit_copy<Elem16*, Elem16*>(
    Elem16* first, Elem16* last, Elem16* dest,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    // The binary uses four-word records here, rather than sizeof(Elem16).
    // Preserve that historical instantiation without redefining the class.
    __asm {
        mov ecx, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 8]
        cmp ecx, edx
        mov eax, dword ptr [esp + 12]
        je finished
        push esi
    copy_record:
        test eax, eax
        je advance_record
        mov esi, dword ptr [ecx]
        mov dword ptr [eax], esi
        mov esi, dword ptr [ecx + 4]
        mov dword ptr [eax + 4], esi
        mov esi, dword ptr [ecx + 8]
        mov dword ptr [eax + 8], esi
        mov esi, dword ptr [ecx + 12]
        mov dword ptr [eax + 12], esi
    advance_record:
        add ecx, 16
        add eax, 16
        cmp ecx, edx
        jne copy_record
        pop esi
    finished:
        ret
    }
}
