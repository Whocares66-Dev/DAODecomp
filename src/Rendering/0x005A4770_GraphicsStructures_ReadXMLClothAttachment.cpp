#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include <xmmintrin.h>
#include <new>

#pragma pack(push, 1)
struct StringTemporary
{
    ECBase::ECString text;
    char marker[0];
    __forceinline StringTemporary() : text()
    {
    }
    __forceinline StringTemporary(const wchar_t *name) : text(name)
    {
    }
    __forceinline void operator=(const ECBase::ECString &other)
    {
        text = other;
    }
    __forceinline operator const ECBase::ECString &() const
    {
        return text;
    }
};
#pragma pack(pop)
typedef StringTemporary AttributeName;

extern ECBase::ECString g_emptyString;

struct TemplateViewTemporary
{
    int storage[4];
    __forceinline TemplateViewTemporary()
    {
    }
};
__forceinline void *FindField(Gff4::FlatRef *ref, unsigned id,
                              const TemplateViewTemporary &out = TemplateViewTemporary())
{
    return ((Gff4::TemplateView *)ref->GetTemplateView((void *)&out))->FindFieldById(id);
}

__forceinline void SetByte(Gff4::FlatRef *ref, unsigned id, bool value)
{
    unsigned char byte = value;
    ref->SetByteField(FindField(ref, id), &byte);
}
__forceinline void SetDword(Gff4::FlatRef *ref, unsigned id, unsigned value)
{
    ref->SetDwordField(FindField(ref, id), &value);
}

class GraphicsStructures
{
  public:
    int ParseClothAttachmentType(void *typeName);
    void ParseVector3Text(const ECBase::ECString &text, float *out);
    void ReadXMLClothAttachment(void *xmlNode, void *ref);
};

// FUNCTION: 0x005A4770
void GraphicsStructures::ReadXMLClothAttachment(void *xmlNode, void *ref)
{
    XML_Document_Node *node = (XML_Document_Node *)xmlNode;
    Gff4::FlatRef *flat = (Gff4::FlatRef *)ref;
    int type;
    type = ParseClothAttachmentType(&node->GetAttribute(AttributeName(L"Type"), g_emptyString));
    unsigned int typeValue = type;
    flat->SetDwordField(FindField(flat, 0x1851), &typeValue);
    SetByte(
        flat, 0x1853,
        ((ECBase::ECString *)&node->GetAttribute(AttributeName(L"TwoWayAttachment"), g_emptyString))->WideToLong() !=
            0);
    SetByte(
        flat, 0x1854,
        ((ECBase::ECString *)&node->GetAttribute(AttributeName(L"TearableAttachment"), g_emptyString))->WideToLong() !=
            0);
    if (type == 2 || type == 3)
    {
        flat->SetStringField(0x1855, &node->GetAttribute(AttributeName(L"ShapeName"), g_emptyString));
        if (type == 3)
        {
            __declspec(align(16)) struct
            {
                float x, y, z, w;
            } posv;
            float *pos = (float *)&posv;
            pos[0] = 0.0;
            pos[1] = 0.0;
            pos[2] = 0.0;
            StringTemporary localPos;
            localPos = node->GetAttribute(AttributeName(L"LocalPos"), g_emptyString);
            if (((unsigned *)&localPos)[5] != 0)
            {
                ParseVector3Text(localPos, pos);
            }
            SetDword(
                flat, 0x1856,
                ((ECBase::ECString *)&node->GetAttribute(AttributeName(L"VertexID"), g_emptyString))->WideToLong());
            flat->SetVector4Field(FindField(flat, 0x1857), pos);
        }
    }
}
