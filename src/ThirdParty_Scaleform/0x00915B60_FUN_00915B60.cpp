#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw() {} };
class GFxStream : public GFxLogBase<GFxStream> {
public:
    int unk4, unk8, unkC;
    int* unk10;
    int unk14;
    LONG* unk18;
    virtual ~GFxStream() throw();
};
// Releases the stream's reference-counted data and associated object.
// FUNCTION: 0x00915B60
GFxStream::~GFxStream() throw() {
    LONG* p = unk18;
    if (InterlockedExchangeAdd(p + 2, -1) - 1 == 0)
        GMemory::Free(p);
    if (unk10) {
        typedef void (__fastcall *Release)(int*, int);
        ((Release)((int*)unk10[2])[1])(unk10, 0);
    }
}

