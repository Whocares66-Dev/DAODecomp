#include <setjmp.h>
#include <windows.h>

struct jpeg_decompress_struct;
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_finish_decompress(jpeg_decompress_struct*);
class GJPEGInputImpl_jpeglib {
    int pad0[2];
    int unk8[191];
    jmp_buf* unk304;
    unsigned char unk308;
    unsigned char unk309;
public:
    int FUN_0090A9E0();
};
// Finishes decompression, recording an error if the JPEG operation fails.

struct GJPEGOutputImpl_jpeglib {
    int unk0;
    int unk4;
    void vfunction4(void* param_1);
};

extern void __cdecl jpeg_copy_critical_parameters(void*, void*);

struct GMemory { static void __stdcall Free(void* ptr); };

struct RefObj { int unk0; int unk4; volatile LONG refCount; };

struct RefPtr {
    RefObj* p;
    // Releases the reference-counted object; frees it when the count hits zero.
    void Release();
};

// From src/ThirdParty_Scaleform/0x0090A9E0_FUN_0090A9E0.cpp
// FUNCTION: 0x0090A9E0
int GJPEGInputImpl_jpeglib::FUN_0090A9E0() {
    if (unk309) return 0;
    if (unk308) {
        if (setjmp(*unk304)) {
            jpeg_destroy((jpeg_decompress_struct*)unk8);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        jpeg_finish_decompress((jpeg_decompress_struct*)unk8);
        unk308 = 0;
    }
    return 1;
}

// From src/ThirdParty_Scaleform/0x0090AFA0_FUN_0090AFA0.cpp
// FUNCTION: 0x0090AFA0
void GJPEGOutputImpl_jpeglib::vfunction4(void* param_1) {
    jpeg_copy_critical_parameters(param_1, (char*)this + 8);
}

// From src/ThirdParty_Scaleform/0x0090B310_FUN_0090B310.cpp
// FUNCTION: 0x0090B310
void RefPtr::Release()
{
    RefObj* obj = p;
    if (InterlockedExchangeAdd(&obj->refCount, -1) - 1 == 0)
        GMemory::Free(obj);
}
