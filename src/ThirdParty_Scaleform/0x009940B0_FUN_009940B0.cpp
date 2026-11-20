namespace GMemory { void* __stdcall Alloc(unsigned int); }
unsigned* __fastcall FUN_009DC6D0(unsigned*);
class GFxDrawingContext { public: GFxDrawingContext(); };
__forceinline void* Initialize(void* result) {
            FUN_009DC6D0((unsigned*)result);
            ((GFxDrawingContext*)((char*)result + 0x1c))->GFxDrawingContext::GFxDrawingContext();
            *(float*)((char*)result + 0xac) = -1.0f;
            *(unsigned short*)((char*)result + 0xb4) = 0;
            *(float*)((char*)result + 0xb0) = -1.0f;
    return result;
}
// Allocates and initializes the drawing context if absent.
// FUNCTION: 0x009940B0
void* __fastcall FUN_009940B0(char* self)
{
    if (*(int*)(self + 0x1c) == 0) {
        void* result = GMemory::Alloc(0xb8);
        result = result ? Initialize(result) : 0;
        *(void* volatile*)(self + 0x1c) = result;
        return result;
    }
    return *(void* volatile*)(self + 0x1c);
}


