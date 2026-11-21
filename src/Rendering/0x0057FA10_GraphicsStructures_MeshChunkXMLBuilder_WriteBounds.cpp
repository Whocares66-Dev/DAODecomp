#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



struct FlatRef {
    void* GetFieldRefById(void* out, unsigned int id);
    TemplateView* GetTemplateView(void* out);
    void SetVector4Field(void* fieldRef, const float* value);
};

}

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    int pad0[0x1e];           // +0x00 .. +0x77
    Gff4::FlatRef flatRef;    // +0x78
    void WriteBounds(const float* boxMin, const float* boxMax, const float* sphere);
};

}

// FUNCTION: 0x0057FA10
void GraphicsStructures::MeshChunkXMLBuilder::WriteBounds(const float* boxMin, const float* boxMax, const float* sphere)
{
    int local1c[3];
    int local10[4];
    Gff4::FlatRef* ref = (Gff4::FlatRef*)local1c;

    flatRef.GetFieldRefById(local1c, 0x1f54);

    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f51), boxMin);
    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f52), boxMax);
    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f53), sphere);
}
