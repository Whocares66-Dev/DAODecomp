namespace GMemory { void __stdcall Free(void*); }
template<class T> struct GArrayDataBase;
void __fastcall FUN_00985E80(void*, void*, unsigned);
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Resize(unsigned); };
// FUNCTION: 0x00934DA0
template<class T> void GArrayDataBase<T>::Resize(unsigned count)
{
    unsigned flags = ((volatile unsigned*)this)[2];
    unsigned cap = flags & 0x3fffffff;
    size = count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || cap <= count) && !(mode & 1)) {
            capacity = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else if (count > cap || count <= (cap >>= 1)) {
        FUN_00985E80(this, (void*)cap, count + (count >> 2));
    }
}
template struct GArrayDataBase<int>;
