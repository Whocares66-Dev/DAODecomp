#include <windows.h>
#include <string.h>

namespace Graphics {
class LockedRect {
public:
    LockedRect();
    int pitch;
    void* bits;
};
}

class Texture {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21(int level, RECT* rect, Graphics::LockedRect* locked, int flags);
    virtual void Slot22(int level);
};

namespace TexManager {

class TGA {
public:
    static bool IsRLETrueColor(void* header);
    static void* DecodeRLE(void* pixels, void* header, void* format);
    static void* DecodeUncompressed(void* pixels, void* header, void* format);
};

class FillTGADataOp {
public:
    virtual bool Execute();
    Texture* texture;
    void* fileData;
    void* header;
    void* format;
};

}

// FUNCTION: 0x0084C4C0
bool TexManager::FillTGADataOp::Execute()
{
    void* header = this->header;
    unsigned char* pixels = (unsigned char*)this->fileData + 0x12;
    void* pvVar2;
    if (TexManager::TGA::IsRLETrueColor(header)) {
        pvVar2 = TexManager::TGA::DecodeRLE(pixels, header, this->format);
    } else {
        pvVar2 = TexManager::TGA::DecodeUncompressed(pixels, header, this->format);
    }
    if (pvVar2 == 0) {
        return false;
    }
    Graphics::LockedRect lr;
    RECT rect;
    rect.bottom = ((unsigned short*)this->header)[7];
    rect.top = 0;
    rect.left = 0;
    rect.right = ((unsigned short*)this->header)[6];
    this->texture->Slot21(0, &rect, &lr, 0);
    unsigned size = (unsigned)((unsigned short*)this->header)[7] * (unsigned)((unsigned short*)this->header)[6] * *(unsigned*)((char*)this->format + 4);
    memcpy(lr.bits, pvVar2, size);
    this->texture->Slot22(0);
    operator delete(pvVar2);
    return true;
}
