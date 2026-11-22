// Isolate StructReader's unused legacy string declaration from the native STL type.
#define wstring StructReaderLegacyWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
// The VC8 intrinsic and SDK headers expose conflicting bit-test overloads.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
inline void* operator new(unsigned int, void* p, int) { return p; }
namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f(bool unitW);
};
}

namespace Gff4 {


}



// experiment only: the ctor at 0x004CC060 leaves its data pointer in eax
class Vector4fInit {
public:
    void* Vector4f(bool unitW);
};

class World {
public:
    float f0;
    float f4;
    float f8;
    float pad0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    int padA[(0xb0 - 0x20) / 4];
    ECBase::ECString name0;
    int padB[(0xe8 - 0xb0 - 0x1c) / 4];
    int unkE8;
    int padC[(0xf4 - 0xec) / 4];
    ECBase::ECString name1;
    ECBase::ECString name2;
    static void __stdcall ReadScatterObject(void* source, void* target);
};

// FUNCTION: 0x00A288E0
void __stdcall World::ReadScatterObject(void* source, void* target)
{
    World* self = (World*)target;
    Gff4::StructReader* reader = (Gff4::StructReader*)source;
    float buf[4];
    self->unkE8 = -1;
    void* tgt = 0;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0xd2d);
    void* s = reader->ReadStringPtr(field, &tgt);
    self->name0.Assign((const wchar_t*)s);
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    float* p = (float*)new (&buf, 0) Math::Vector4f(true);
    self->f10 = p[0];
    self->f14 = p[1];
    self->f18 = p[2];
    tgt = 0;
    self->f1c = p[3];
    field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0xd2e);
    s = reader->ReadStringPtr(field, &tgt);
    self->name1.Assign((const wchar_t*)s);
    self->name2.Assign(L"-1");
}

