#include <string.h>
#include <vector>
// Supply the inline lifecycle declarations omitted by the verified header.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end
inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
__forceinline void Add(Gff4::Template& t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}
namespace Gff4 {
struct FlatFile {
    int pad[1];
    unsigned int SetRootTemplate(Template* tmpl);
    int AddAlignedTemplate(const unsigned int* def);
};
}

extern int g_meshVertexDeclaratorTemplate;
extern int g_meshChunkBoundsTemplate;
extern int g_meshChunkTemplate;

namespace GraphicsStructures {
class MeshBuilderXML2 {
public:
    int pad0[17];
    Gff4::FlatFile unk44;
    void DefineMeshTemplates();
};
}

// FUNCTION: 0x00582CD0
void GraphicsStructures::MeshBuilderXML2::DefineMeshTemplates()
{
    static int s_additionalStreamTemplate;

    Gff4::Template decl(0x6c636564);
    Add(decl, 0x1f5a, 5);
    Add(decl, 0x1f5b, 5);
    Add(decl, 0x1f5c, 4);
    Add(decl, 0x1f5d, 4);
    Add(decl, 0x1f5e, 4);
    Add(decl, 0x1f5f, 4);
    g_meshVertexDeclaratorTemplate = unk44.AddAlignedTemplate(&decl.templateId);

    Gff4::Template bnds(0x73646e62);
    Add(bnds, 0x1f51, 0xc);
    Add(bnds, 0x1f52, 0xc);
    Add(bnds, 0x1f53, 0xc);
    g_meshChunkBoundsTemplate = unk44.AddAlignedTemplate(&bnds.templateId);

    Gff4::Template strm(0x6d727473);
    Add(strm, 0x1f58, 0x80000000);
    Add(strm, 0x1f4c, 4);
    Add(strm, 0x1f4d, 4);
    Add(strm, 0x1f4e, 4);
    Add(strm, 0x1f4f, 0);
    Add(strm, 0x1f50, 0);
    s_additionalStreamTemplate = unk44.AddAlignedTemplate(&strm.templateId);

    Gff4::Template chnk(0x6b6e6863);
    Add(chnk, 2, 0xe);
    Add(chnk, 8000, 4);
    Add(chnk, 0x1f41, 4);
    Add(chnk, 0x1f42, 4);
    Add(chnk, 0x1f43, 4);
    Add(chnk, 0x1f44, 4);
    Add(chnk, 0x1f45, 4);
    Add(chnk, 0x1f46, 4);
    Add(chnk, 0x1f47, 4);
    Add(chnk, 0x1f48, 4);
    Add(chnk, 0x1f49, 4);
    Add(chnk, 0x1f54, g_meshChunkBoundsTemplate | 0x40000000);
    Add(chnk, 0x1f4b, s_additionalStreamTemplate | 0xc0000000);
    Add(chnk, 0x1f59, g_meshVertexDeclaratorTemplate | 0xc0000000);
    Add(chnk, 0x1f62, 4);
    g_meshChunkTemplate = unk44.AddAlignedTemplate(&chnk.templateId);

    Gff4::Template mesh(0x6873656d);
    Add(mesh, 2, 0xe);
    Add(mesh, 0x1f60, 4);
    Add(mesh, 0x1f55, g_meshChunkTemplate | 0xe0000000);
    Add(mesh, 0x1f56, 0x80000000);
    Add(mesh, 0x1f61, 0);
    Add(mesh, 0x1f57, 0x80000000);
    unk44.SetRootTemplate(&mesh);
}
