#include "GraphicsStructures/MeshXMLBuilder.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"

static __forceinline void SetOffsetById(Gff4::FlatRef& r, Gff4::TemplateView& tv, unsigned int id, unsigned int val)
{
    r.SetOffsetField(r.GetTemplateView(&tv)->FindFieldById(id), val);
}

static __forceinline void SetByteById(Gff4::FlatRef& r, Gff4::TemplateView& tv, unsigned int id, unsigned char val)
{
    r.SetByteField(r.GetTemplateView(&tv)->FindFieldById(id), &val);
}

// FUNCTION: 0x00580B30
void GraphicsStructures::MeshXMLBuilder::WriteVertexAndIndexData(int a1, int a2, int a3, int a4, bool flag)
{
    Gff4::TemplateView tv;
    Gff4::FlatRef* r = &flatRef40;
    Gff4::FlatFile* file = r->file;
    SetOffsetById(*r, tv, 0x1f56, file->AppendByteArray((unsigned int)a3, (const void*)a1));
    SetByteById(*r, tv, 0x1f61, (unsigned char)flag);
    const void* indices = (const void*)a2;
    if ((unsigned int)a4 > 0) {
        Gff4::FlatFile* file2 = r->file;
        SetOffsetById(*r, tv, 0x1f57, file2->AppendByteArray((unsigned int)a4, indices));
    }
}
