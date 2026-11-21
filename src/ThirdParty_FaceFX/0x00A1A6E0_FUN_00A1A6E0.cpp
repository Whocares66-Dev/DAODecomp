// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 228 function bytes identical, EH helper bytes also agree; only two false name-reference errors remain. TOOL BUG tools/daodb.py names_agree line 254 scans embedded FUN_00A1A6E0 in compiler-generated __ehhandler and __ehfuncinfo names and demands their targets equal the parent function address, incorrectly rejecting actual EH targets 0x00AC9A49 and 0x00BE50A4. Kept required unnamed function name rather than inventing a name to bypass checker. Exact matched FUN_00A140E0 helper body eliminates spurious local-field reloads; normal inline per-field swapValue reproduces swap order with no barriers or volatile. Allocation locals, pointer/index caching, constructor forms, type qualifiers, placement construction and loop forms were checked; final natural source is byte identical. No name proposed without evidence.
#include <new>
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
// Destroys the elements and frees their backing storage.
// Matched helper body enables VC8 to track the local storage across calls.
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
class FxFaceGraphNodeUserProperty { int unk0[8]; public: FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&); };
template<class T> __forceinline T* allocate(unsigned n) { if (n == 0) return 0; return (T*)FxAlloc(n * sizeof(T)); }
template<class T> __forceinline void construct(T* p, const T& v) { new (p) T(v); }
template<class T> __forceinline void swapValue(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}
template<class T> class FxArray {
    struct Storage {
        T* data;
        unsigned capacity, size;
        Storage(unsigned n) : data(allocate<T>(n)), capacity(n), size(0) {}
        ~Storage() { FUN_00A140E0(this); }
    } s;
public: void FUN_00A1A6E0(unsigned n);
};
template<class T> void FxArray<T>::FUN_00A1A6E0(unsigned n) {
    if (n > s.capacity) {
        Storage temp(n);
        while (temp.size < s.size) {
            construct(temp.data + temp.size, s.data[temp.size]);
            ++temp.size;
        }
        swapValue(s.data, temp.data);
        swapValue(s.capacity, temp.capacity);
        swapValue(s.size, temp.size);
    }
}
}}
// Grows storage and copies its properties.
// FUNCTION: 0x00A1A6E0 OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>::FUN_00A1A6E0
template class OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>;
