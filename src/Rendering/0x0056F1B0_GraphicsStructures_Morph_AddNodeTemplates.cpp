#include <string.h>
#include <vector>
// The verified specialization omits vector cleanup; supply that missing declaration locally.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end
inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
namespace Gff4 {
struct AlignedDef;
class FlatFile { public: int AddAlignedTemplate(const AlignedDef*); };
}
__forceinline void Add(Gff4::Template& t, unsigned id, unsigned v) { t.AddField(id, Gff4::FieldType(v)); }
__forceinline Gff4::Template MakeTemplate(unsigned id) { return Gff4::Template(id); }
namespace GraphicsStructures {
class Morph {
public:
    struct NodeTemplates { unsigned int node, position, vector, factor; };
    static NodeTemplates AddNodeTemplates(Gff4::FlatFile* flatFile);
};
// FUNCTION: 0x0056F1B0
Morph::NodeTemplates Morph::AddNodeTemplates(Gff4::FlatFile* flatFile)
{
    Gff4::Template t2(0x6d727074);
    Add(t2, 2, 0xe);
    Add(t2, 0x59db, 0xe);
    unsigned int uVar1 = flatFile->AddAlignedTemplate((const Gff4::AlignedDef*)&t2);
    Gff4::Template t4(0x6d727076);
    Add(t4, 2, 0xe);
    Add(t4, 0x11, 0x8000000c);
    unsigned int uVar2 = flatFile->AddAlignedTemplate((const Gff4::AlignedDef*)&t4);
    Gff4::Template t6(0x6d727066);
    Add(t6, 2, 0xe);
    Add(t6, 0x59df, 8);
    unsigned int uVar3 = flatFile->AddAlignedTemplate((const Gff4::AlignedDef*)&t6);
    Gff4::Template t8(0x65646f6e);
    Add(t8, 2, 0xe);
    Add(t8, 4, 10);
    Add(t8, 0x1f58, 0x80000008);
    Add(t8, 0x1f4d, 4);
    Add(t8, 0x59dc, uVar1 | 0xc0000000);
    Add(t8, 0x59dd, uVar2 | 0xc0000000);
    Add(t8, 0x59de, uVar3 | 0xc0000000);
    NodeTemplates result;
    result.node = flatFile->AddAlignedTemplate((const Gff4::AlignedDef*)&t8);
    result.position = uVar1;
    result.vector = uVar2;
    result.factor = uVar3;
    return result;
}
}
