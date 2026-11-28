#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct BoolValue
{
    bool v;
    __forceinline BoolValue(bool b) : v(b)
    {
    }
};
struct GASValue
{
    unsigned char type;
    char pad1[3];
    bool b;
    void FUN_00983360();
    __forceinline void SetBool(BoolValue v)
    {
        FUN_00983360();
        b = v.v;
        type = 2;
    }
    __forceinline void SetUndefined()
    {
        FUN_00983360();
        type = 0;
    }
};
struct GASStringNode;
struct GASStringManager
{
    char pad0[0x108];
    GASStringNode *builtin;
};

struct GASString
{
    GASStringNode *node;
};
struct GASObjectData
{
    char pad0[0x294];
    unsigned char flag;
};
struct GASObject
{
    char pad0[0x20];
    GASObjectData *data;
    bool FUN_009C7860(GASEnvironment *env, const GASString &name, GASValue *val);
};
struct GASGlobalObject : GASObject
{
    bool FUN_0093A640(GASEnvironment *env, const GASString &name, GASValue *val);
};
// Returns the global object's boolean flag for its built-in string key, or
// delegates to GASObject.
// From src/ThirdParty_Scaleform/0x0093A640_FUN_0093A640.cpp
// FUNCTION: 0x0093A640
bool GASGlobalObject::FUN_0093A640(GASEnvironment *env, const GASString &name, GASValue *val)
{
    if (name.node == reinterpret_cast<GASStringManager *>(env->unk78)->builtin)
    {
        unsigned char f = data->flag;
        if (f)
        {
            val->SetBool(f == 1);
            return true;
        }
        val->SetUndefined();
        return false;
    }
    return GASObject::FUN_009C7860(env, name, val);
}

// Frees the morph character definition when bit 0 of the flag argument is set.
#include "gfx/GMemory.h"

class GFxMorphCharacterDef
{
  public:
    ~GFxMorphCharacterDef();
    GFxMorphCharacterDef *vfunction1(unsigned char flags);
};

// From src/ThirdParty_Scaleform/0x0095DD50_FUN_0095DD50.cpp
// FUNCTION: 0x0095DD50
GFxMorphCharacterDef *GFxMorphCharacterDef::vfunction1(unsigned char flags)
{
    this->GFxMorphCharacterDef::~GFxMorphCharacterDef();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}

template <class T, int PageShift> struct GPodBVector
{
    int pad0[3];
    T **pages;
};

typedef GPodBVector<unsigned char, 12> PageTable;

struct Reader
{
    PageTable *object;
    unsigned GetByte(unsigned index) const;
};

struct PagedByteReader
{
    PageTable *object;
    unsigned pos;
    short xMin, yMin, xMax, yMax;
    int pad10[6];

    PagedByteReader(PageTable *object);
    void FUN_0095F1A0(unsigned pos);
    void Convert(float *out);
};

template <class T> struct GFxCompactedFont
{
    int pad0[4];
    Reader reader;
    unsigned glyphCount;
    unsigned glyphTableOffset;

    void FUN_00960960(unsigned index, float *out);
};

// Converts glyph bounds to floats, using the stored advance for an empty glyph
// rectangle.
// From src/ThirdParty_Scaleform/0x00960960_FUN_00960960.cpp
// FUNCTION: 0x00960960
template <> void GFxCompactedFont<PageTable>::FUN_00960960(unsigned index, float *out)
{
    PagedByteReader bounds(reader.object);
    unsigned entry = glyphTableOffset + index * 8;
    bounds.FUN_0095F1A0(reader.GetByte(entry + 4));
    if (bounds.xMin >= bounds.xMax || bounds.yMin >= bounds.yMax)
    {
        unsigned lowOffset = entry + 2;
        unsigned highOffset = lowOffset + 1;
        bounds.yMax = 0;
        bounds.yMin = 0;
        bounds.xMin = 0;
        unsigned char **pages = reader.object->pages;
        bounds.xMax = (pages[highOffset >> 12][highOffset & 0xfff] << 8) | pages[lowOffset >> 12][lowOffset & 0xfff];
    }
    bounds.Convert(out);
}
