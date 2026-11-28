#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
// FlatRef's dependency declaration has a separate, incomplete layout.
#include "Gff4/FlatRef.h"
#include "XMLParser3000/XMLNodeBuilder.h"
// Keep the XML header's legacy string declarations separate from the STL.
namespace XMLStandard
{
using std::pair;
using std::vector;
} // namespace XMLStandard
#include "XML_Document_Node.h"
extern ECBase::ECString g_emptyString;
class AttributeText : public ECBase::ECString
{
  public:
    AttributeText(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    AttributeText(const char *s) : ECBase::ECString(s)
    {
    }
};
#define XML_STRING(s) ((ECBase::ECString &)AttributeText(s))
class GraphicsStructures
{
  public:
    void ReadXMLSplatParticle(XML_Document_Node *, Gff4::FlatRef *);
    void ParseVector4Text(const ECBase::ECString &, float *);
    unsigned char ParseFlipbookType(void *);
};
#define FLOAT_FIELD(name, id)                                                                                          \
    {                                                                                                                  \
        float v;                                                                                                       \
        Gff4::TemplateView t;                                                                                          \
        out->SetFloatField(                                                                                            \
            ((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(id),                                       \
            &(v = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L##name), XML_STRING(L"0")))->WideToFloat()));   \
    }
#define INT_FIELD(name, id)                                                                                            \
    {                                                                                                                  \
        unsigned v;                                                                                                    \
        Gff4::TemplateView t;                                                                                          \
        out->SetDwordField(                                                                                            \
            ((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(id),                                       \
            &(v = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L##name), XML_STRING(L"0")))->WideToLong()));    \
    }
#define BYTE_FIELD(id, val)                                                                                            \
    {                                                                                                                  \
        b = (val);                                                                                                     \
        Gff4::TemplateView t;                                                                                          \
        out->SetByteField(((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(id), &b);                    \
    }
// FUNCTION: 0x005A1960
void GraphicsStructures::ReadXMLSplatParticle(XML_Document_Node *node, Gff4::FlatRef *out)
{
    unsigned char b;
    float color[4];
    color[0] = 0.0;
    color[1] = 0.0;
    color[2] = 0.0;
    color[3] = 0.0;
    ParseVector4Text(
        (ECBase::ECString &)node->GetAttribute(XML_STRING(L"AgeMapColorMultiplier"), XML_STRING("1 1 1 1")), color);
    FLOAT_FIELD("Width", 0x18a6)
    FLOAT_FIELD("Height", 0x18a7)
    INT_FIELD("NumSamplesW", 0x18a8)
    INT_FIELD("NumSamplesH", 0x18a9)
    FLOAT_FIELD("OrientationRangeRadians", 0x18aa)
    FLOAT_FIELD("Lifespan", 0x18ab)
    out->SetStringField(0x18b4, &node->GetAttribute(XML_STRING(L"MaterialObject"), g_emptyString));
    {
        Gff4::TemplateView t;
        out->SetDword4Field(((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(0x18c8), (unsigned *)color);
    }
    unsigned int flip = ParseFlipbookType(&node->GetAttribute(XML_STRING(L"FlipbookType"), g_emptyString));
    BYTE_FIELD(0x18ac, flip)
    int rows = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L"FlipbookRows"), g_emptyString))->WideToLong();
    int cols = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L"FlipbookColumns"), g_emptyString))->WideToLong();
    BYTE_FIELD(0x18ae, rows)
    BYTE_FIELD(0x18af, cols)
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(
            ((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(0x18ad),
            &(v = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L"FramesPerSecond"), g_emptyString))
                      ->WideToFloat()));
    }
    {
        Gff4::TemplateView t;
        out->SetByteField(
            ((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(0x18b0),
            &(b = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L"RandomStartFrame"), g_emptyString))
                      ->WideToLong() != 0));
    }
    {
        Gff4::TemplateView t;
        out->SetByteField(((Gff4::TemplateView *)out->GetTemplateView(&t))->FindFieldById(0x18c5),
                          &(b = ((ECBase::ECString *)&node->GetAttribute(XML_STRING(L"HoldLastFrame"), g_emptyString))
                                    ->WideToLong() != 0));
    }
}
