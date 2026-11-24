#include "../../include/TexManager/FillTGADataOp.h"

// From src/Rendering/0x0084C4C0_TexManager_FillTGADataOp_Execute.cpp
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
    this->texture->LockLevel(0, (int*)&rect, &lr, 0);
    unsigned size = (unsigned)((unsigned short*)this->header)[7] * (unsigned)((unsigned short*)this->header)[6] * *(unsigned*)((char*)this->format + 4);
    memcpy(lr.bits, pvVar2, size);
    this->texture->UnlockLevel(0);
    operator delete(pvVar2);
    return true;
}

TexManager::FillTGADataOp* MakeFillTGADataOp() { return new TexManager::FillTGADataOp; }


