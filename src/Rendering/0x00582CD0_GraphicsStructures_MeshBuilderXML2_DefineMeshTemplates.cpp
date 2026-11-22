#include <string.h>
namespace std {
template<class T> struct vector {
    int pad[4];
};
template<> struct vector<void*> {
    int pad[4];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct FieldType {
private:
    unsigned int value;
public:
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

struct Template {
    unsigned int templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    Template(unsigned int id) : fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void Add(unsigned int id, unsigned int type) { AddField(id, FieldType(type)); }
    ~Template() {}
};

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
    decl.Add(0x1f5a, 5);
    decl.Add(0x1f5b, 5);
    decl.Add(0x1f5c, 4);
    decl.Add(0x1f5d, 4);
    decl.Add(0x1f5e, 4);
    decl.Add(0x1f5f, 4);
    g_meshVertexDeclaratorTemplate = unk44.AddAlignedTemplate(&decl.templateId);

    Gff4::Template bnds(0x73646e62);
    bnds.Add(0x1f51, 0xc);
    bnds.Add(0x1f52, 0xc);
    bnds.Add(0x1f53, 0xc);
    g_meshChunkBoundsTemplate = unk44.AddAlignedTemplate(&bnds.templateId);

    Gff4::Template strm(0x6d727473);
    strm.Add(0x1f58, 0x80000000);
    strm.Add(0x1f4c, 4);
    strm.Add(0x1f4d, 4);
    strm.Add(0x1f4e, 4);
    strm.Add(0x1f4f, 0);
    strm.Add(0x1f50, 0);
    s_additionalStreamTemplate = unk44.AddAlignedTemplate(&strm.templateId);

    Gff4::Template chnk(0x6b6e6863);
    chnk.Add(2, 0xe);
    chnk.Add(8000, 4);
    chnk.Add(0x1f41, 4);
    chnk.Add(0x1f42, 4);
    chnk.Add(0x1f43, 4);
    chnk.Add(0x1f44, 4);
    chnk.Add(0x1f45, 4);
    chnk.Add(0x1f46, 4);
    chnk.Add(0x1f47, 4);
    chnk.Add(0x1f48, 4);
    chnk.Add(0x1f49, 4);
    chnk.Add(0x1f54, g_meshChunkBoundsTemplate | 0x40000000);
    chnk.Add(0x1f4b, s_additionalStreamTemplate | 0xc0000000);
    chnk.Add(0x1f59, g_meshVertexDeclaratorTemplate | 0xc0000000);
    chnk.Add(0x1f62, 4);
    g_meshChunkTemplate = unk44.AddAlignedTemplate(&chnk.templateId);

    Gff4::Template mesh(0x6873656d);
    mesh.Add(2, 0xe);
    mesh.Add(0x1f60, 4);
    mesh.Add(0x1f55, g_meshChunkTemplate | 0xe0000000);
    mesh.Add(0x1f56, 0x80000000);
    mesh.Add(0x1f61, 0);
    mesh.Add(0x1f57, 0x80000000);
    unk44.SetRootTemplate(&mesh);
}
