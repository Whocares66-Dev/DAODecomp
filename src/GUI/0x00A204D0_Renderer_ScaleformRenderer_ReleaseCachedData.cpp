namespace Graphics {
class Driver {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
    virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22();
    virtual void slot23(int handle);
};
void* __cdecl GetSubmitDriver();
}

void __cdecl ECMemory_Free(void* p);

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Renderer {
struct CachedDataEntry {
    int unk0;
    int unk4;
};

class ScaleformRenderer {
public:
    void ReleaseCachedData(void* data, int type);
};
}

// FUNCTION: 0x00A204D0
void Renderer::ScaleformRenderer::ReleaseCachedData(void* data, int type)
{
    if (data != 0) {
        CachedDataEntry* d = (CachedDataEntry*)data;
        if (type == 2) {
            int h = d->unk4;
            if (h != 0) {
                Graphics::Driver* drv = (Graphics::Driver*)Graphics::GetSubmitDriver();
                drv->slot23(h);
                d->unk4 = 0;
            }
        } else if (type == 1) {
            int* p = (int*)d->unk4;
            if (p != 0) {
                if (*p != 0) {
                    Graphics::Driver* drv = (Graphics::Driver*)Graphics::GetSubmitDriver();
                    drv->slot23(*p);
                    *p = 0;
                }
                ECMemory::Free(p);
                d->unk4 = 0;
            }
        }
    }
}
