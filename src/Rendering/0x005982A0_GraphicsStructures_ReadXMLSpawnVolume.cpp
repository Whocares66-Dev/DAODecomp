// Keep the verified string implementation separate from the XML header's
// auxiliary string.
#define std ECStringStd
#include "ECBase/ECString.h"
#include <vector>
#undef std
namespace std
{
using ECStringStd::pair;
using ECStringStd::vector;
} // namespace std
#include "Gff4/TemplateView.h"
#include "Gff4/FlatRef.h"
// XML_Document_Node carries an older ECString declaration of the same size.
// Preserve the auxiliary string's 28-byte layout and expose its character
// buffer to MSVC's stack protection analysis.
#define raw :0;                                                                                                        \
    wchar_t buffer[10];                                                                                                \
    typedef int raw
#include "XML_Document_Node.h"
#undef raw

extern ECBase::ECString g_emptyString;
namespace Gff4
{
struct FieldBuf
{
    int a, b, c, d;
};
} // namespace Gff4

typedef ECBase::ECString XMLString;

struct __declspec(align(16)) V4
{
    float x, y, z, w;
};

class GraphicsStructures
{
  public:
    void ParseVector3Text(const ECBase::ECString &text, float *out);
    void ReadXMLSpawnVolume(void *xmlNode, void *flatRef);
};

struct WTmp : ECBase::ECString
{
    WTmp(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

struct SpawnVolumeType : ECBase::ECString
{
    SpawnVolumeType(const ECBase::ECString &s) : ECBase::ECString(s)
    {
    }
    __forceinline char EqualsNoCase(const wchar_t *s)
    {
        typedef char (ECBase::ECString::*RawCompare)(const wchar_t *);
        return (((ECBase::ECString *)this)
                    ->*(RawCompare)(bool (ECBase::ECString::*)(const wchar_t *))&ECBase::ECString::EqualsNoCase)(s);
    }
};

// FUNCTION: 0x005982A0
void GraphicsStructures::ReadXMLSpawnVolume(void *xmlNode, void *flatRef)
{
    XML_Document_Node *node = (XML_Document_Node *)xmlNode;
    Gff4::FlatRef *flat = (Gff4::FlatRef *)flatRef;
    Gff4::FieldBuf tmp;
    struct
    {
        V4 axisv, maxcv, mincv;
    } vectors;
    float *axis = (float *)&vectors.axisv;
    float *minc = (float *)&vectors.mincv;
    float *maxc = (float *)&vectors.maxcv;
    SpawnVolumeType type(node->GetAttribute((const XMLString &)WTmp(L"SpawnVolumeType"), (XMLString &)WTmp(L"Mesh")));
    int kind = 0;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    minc[0] = 0.0f;
    minc[1] = 0.0f;
    minc[2] = 0.0f;
    maxc[0] = 0.0f;
    maxc[1] = 0.0f;
    maxc[2] = 0.0f;
    if (type.EqualsNoCase(L"Sphere") == 1)
    {
        kind = 1;
        flat->SetFloatField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x188e),
                            &(const float &)(((ECBase::ECString &)node->GetAttribute((const XMLString &)WTmp(L"Radius"),
                                                                                     (XMLString &)WTmp(L"1")))
                                                 .WideToFloat()));
    }
    else if (type.EqualsNoCase(L"Cylinder") == 1)
    {
        kind = 2;
        ParseVector3Text(node->GetAttribute((const XMLString &)WTmp(L"Axis"), (XMLString &)WTmp(L"0 0 1")), axis);
        flat->SetFloatField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x188e),
                            &(const float &)(((ECBase::ECString &)node->GetAttribute((const XMLString &)WTmp(L"Radius"),
                                                                                     (XMLString &)WTmp(L"1")))
                                                 .WideToFloat()));
        flat->SetFloatField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x188f),
                            &(const float &)(((ECBase::ECString &)node->GetAttribute((const XMLString &)WTmp(L"Length"),
                                                                                     (XMLString &)WTmp(L"1")))
                                                 .WideToFloat()));
        flat->SetVector4Field(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x1890), axis);
    }
    else if (type.EqualsNoCase(L"Box") == 1)
    {
        kind = 3;
        ParseVector3Text(node->GetAttribute((const XMLString &)WTmp(L"MinCorner"), (XMLString &)WTmp(L"0 0 0")), minc);
        ParseVector3Text(node->GetAttribute((const XMLString &)WTmp(L"MaxCorner"), (XMLString &)WTmp(L"1 1 1")), maxc);
        flat->SetVector4FieldById(0x1891, minc);
        flat->SetVector4FieldById(0x1892, maxc);
    }
    flat->SetByteField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x188d),
                       &(const unsigned char &)((unsigned char)kind));
    flat->SetByteField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x179d),
                       &(const unsigned char &)((unsigned char)(((ECBase::ECString &)node->GetAttribute(
                                                                     (const XMLString &)WTmp(L"SpawnWithinVolume"),
                                                                     (XMLString &)g_emptyString))
                                                                    .WideToLong() != 0)));
    flat->SetByteField(
        ((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x179e),
        &(const unsigned char &)((
            unsigned char)(((ECBase::ECString &)node->GetAttribute((const XMLString &)WTmp(L"InvertSpawnVolumeNormals"),
                                                                   (XMLString &)g_emptyString))
                               .WideToLong() != 0)));
    flat->SetByteField(
        ((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x1893),
        &(const unsigned char &)((
            unsigned char)(((ECBase::ECString &)node->GetAttribute(
                                (const XMLString &)WTmp(L"UseVolumeNormalsForDirection"), (XMLString &)g_emptyString))
                               .WideToLong() != 0)));
}
