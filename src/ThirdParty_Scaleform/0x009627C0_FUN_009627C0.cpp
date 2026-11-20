struct GMemory {
    static void __stdcall Free(void* ptr);
};
struct Table;
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
class GFxFont : public GRefCountBaseImpl {
public:
    float unk10, unk14, unk18;
    int unk1C;
    virtual ~GFxFont() throw() {}
};
struct Node;
struct NodeOps { void* f0; void (__fastcall *release)(Node* n, int zero); };
struct Node { int a, b; NodeOps* ops; };
struct Buf28 { void* data; void Reset(int v); };
struct Part44 { void Destroy(); };
template<class T> struct GArrayDataBase { void Clear(); };
typedef GArrayDataBase<int> ArrayBase;
void __fastcall FUN_0090B3D0(Table** self);
class GFxFontData : public GFxFont {
public:
    char* unk20;
    Node* unk24;
    Buf28 unk28;
    int unk2C, unk30;
    Table* unk34;
    ArrayBase unk38;
    int unk3C, unk40;
    Part44 unk44;
    virtual ~GFxFontData() throw();
};
// Destroys the font data: releases its buffers, tables and shared node, then the base font.
// FUNCTION: 0x009627C0
GFxFontData::~GFxFontData() throw()
{
    unk28.Reset(0);
    if (unk20) {
        GMemory::Free(unk20);
        unk20 = 0;
    }
    unk44.Destroy();
    unk38.Clear();
    FUN_0090B3D0(&unk34);
    unk28.Reset(0);
    if (unk28.data)
        GMemory::Free(unk28.data);
    if (unk24)
        unk24->ops->release(unk24, 0);
}
