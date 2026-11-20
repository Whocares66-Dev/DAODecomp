#include <windows.h>

class GFxResource {
public:
    virtual ~GFxResource();
    LONG unk4;
    void* unk8;
    void Release();
};

// FUNCTION: 0x0090BB60
void GFxResource::Release()
{
    if (InterlockedExchangeAdd(&unk4, -1) - 1 == 0) {
        if (unk8) {
            typedef void (__thiscall *Callback)(void*, GFxResource*);
            (*(Callback**)unk8)[1](unk8, this);
            unk8 = 0;
        }
        delete this;
    }
}
