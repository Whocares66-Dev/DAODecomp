class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxButtonCharacterDef {
public:
    ~GFxButtonCharacterDef();
    GFxButtonCharacterDef* vfunction1(unsigned char flags);
};

// FUNCTION: 0x009724B0
GFxButtonCharacterDef* GFxButtonCharacterDef::vfunction1(unsigned char flags)
{
    this->GFxButtonCharacterDef::~GFxButtonCharacterDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
