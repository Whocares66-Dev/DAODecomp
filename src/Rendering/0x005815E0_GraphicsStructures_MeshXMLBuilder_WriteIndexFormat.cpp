// Candidate for 0x005815E0 GraphicsStructures::MeshXMLBuilder::WriteIndexFormat. Check: python tools/daocheck.py <this file>

// FlatRef.h carries an older TemplateView declaration. Keep it separate from
// the verified TemplateView used below; only the void* view overload is used.
#define TemplateView FlatRefHeaderTemplateView
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef TemplateView
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Stub {
struct Obj { char pad[0x34]; unsigned int dw34; };
class Holder {
public:
    Obj* GetDword_0x0();
};
}

namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    int pad0[2];
    int field8;
    int pad1[(0x28 - 0xc) / 4];
    Stub::Holder holder28;
    int pad2[(0x40 - 0x2c) / 4];
    Gff4::FlatRef flatRef40;
    void WriteIndexFormat();
};
}

// FUNCTION: 0x005815E0
void GraphicsStructures::MeshXMLBuilder::WriteIndexFormat()
{
    unsigned int buf[5];
    flatRef40.SetStringField(2, &field8);
    buf[0] = holder28.GetDword_0x0()->dw34;
    flatRef40.SetDwordField(
        ((Gff4::TemplateView*)flatRef40.GetTemplateView(&buf[1]))->FindFieldById(0x1f60),
        &buf[0]);
}
