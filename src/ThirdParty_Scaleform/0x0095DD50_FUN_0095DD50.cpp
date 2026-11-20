// Frees the morph character definition when bit 0 of the flag argument is set.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMorphCharacterDef {
public:
    ~GFxMorphCharacterDef();
    GFxMorphCharacterDef* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0095DD50
GFxMorphCharacterDef* GFxMorphCharacterDef::vfunction1(unsigned char flags)
{
    this->GFxMorphCharacterDef::~GFxMorphCharacterDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
