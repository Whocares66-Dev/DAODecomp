#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
// The Windows SDK and compiler intrinsics use different pointer types.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Resources.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate the older auxiliary declarations embedded in StructReader.h.
#define wstring StructReaderWString
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef wstring

inline Resources::~Resources() { Release(); }

class TintBlock : public std::wstring {
public:
    Math::VectorUA4f f1c;
    Math::VectorUA4f f2c;
    Math::VectorUA4f f3c;
    Math::VectorUA4f f4c;
    Math::VectorUA4f f5c;
    Math::VectorUA4f f6c;
    Math::VectorUA4f f7c;
    Math::VectorUA4f f8c;
    Math::VectorUA4f f9c;
    Math::VectorUA4f fac;
};

class GraphicsStructures {
public:
    static void* __cdecl GetZeroVector4(void);
};

extern int DAT_00AF046C;

struct Vec4Temp {
    float x, y, z, w;
};
__declspec(align(16)) struct Vec4Aligned {
    float x, y, z, w;
};

class TintFile {
public:
    bool Load(TintBlock* block, std::wstring* name);
};

// FUNCTION: 0x00749600
bool TintFile::Load(TintBlock* block, std::wstring* name)
{
    if (name->size != 0) {
        Resources res = Resources::Find(name, DAT_00AF046C);
        if (res.resource != 0) {
            unsigned __int64 viewStorage;
            Gff4::ImageView& view = reinterpret_cast<Gff4::ImageView&>(viewStorage);
            unsigned int size = res.Size();
            view.unk0 = (unsigned int)res.Data();
            view.unk4 = size;
            if (view.unk0 != 0 && size > 0x1c &&
                *(int*)view.unk0 == 0x20464647 &&
                ((int*)view.unk0)[1] == 0x302e3456) {
                struct Locals { Gff4::StructReader reader; Vec4Temp one; Vec4Aligned out; } locals;
                view.GetRootStructReader(&locals.reader);

                block->f1c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.one, 0x36b8, GraphicsStructures::GetZeroVector4()));
                block->f2c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.one, 0x36b9, GraphicsStructures::GetZeroVector4()));

                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f4c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 14000, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f5c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b1, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f6c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b2, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f3c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b6, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f8c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b3, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f9c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b4, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->fac.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b5, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f7c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b7, &locals.one));
                return true;
            }
        }
    }
    return false;
}

