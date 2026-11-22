#include "Gff4/TemplateView.h"
// FlatRef.h redeclares TemplateView incompatibly; XML_Document_Node.h lacks
// the narrow string and ECString constructors needed for these temporaries.
namespace std { class wstring { public: int raw[7]; wstring(const wchar_t*); wstring(const char*); ~wstring(); }; }
class String { public: int WideToLong(); float WideToFloat(); };
namespace ECBase { class ECString: public std::wstring { public: ECString(const wchar_t* s):std::wstring(s){} ECString(const char* s):std::wstring(s){} }; }
class XML_Document_Node { public: ECBase::ECString& GetAttribute(const ECBase::ECString&, const ECBase::ECString&); };
extern ECBase::ECString g_emptyString;
namespace Gff4 { class FlatRef { public: TemplateView* GetTemplateView(TemplateView*); void SetFloatField(void*,const float*); void SetDwordField(void*,const unsigned*); void SetDword4Field(void*,const unsigned*); void SetByteField(void*,const unsigned char*); void SetStringField(unsigned,void*); }; }
class GraphicsStructures { public: void ReadXMLSplatParticle(XML_Document_Node*,Gff4::FlatRef*); void ParseVector4Text(const std::wstring&,float*); unsigned char ParseFlipbookType(void*); };
#define FLOAT_FIELD(name,id) { float v; Gff4::TemplateView t; out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(id),&(v=((String*)&node->GetAttribute(ECBase::ECString(L##name),ECBase::ECString(L"0")))->WideToFloat())); }
#define INT_FIELD(name,id) { unsigned v; Gff4::TemplateView t; out->SetDwordField(out->GetTemplateView(&t)->FindFieldById(id),&(v=((String*)&node->GetAttribute(ECBase::ECString(L##name),ECBase::ECString(L"0")))->WideToLong())); }
#define BYTE_FIELD(id,val) { b=(val); Gff4::TemplateView t; out->SetByteField(out->GetTemplateView(&t)->FindFieldById(id),&b); }
// FUNCTION: 0x005A1960
void GraphicsStructures::ReadXMLSplatParticle(XML_Document_Node* node,Gff4::FlatRef* out) {
 unsigned char b;
 float color[4]; color[0]=0.0; color[1]=0.0; color[2]=0.0; color[3]=0.0;
 ParseVector4Text(node->GetAttribute(ECBase::ECString(L"AgeMapColorMultiplier"),ECBase::ECString("1 1 1 1")),color);
 FLOAT_FIELD("Width",0x18a6)
 FLOAT_FIELD("Height",0x18a7)
 INT_FIELD("NumSamplesW",0x18a8)
 INT_FIELD("NumSamplesH",0x18a9)
 FLOAT_FIELD("OrientationRangeRadians",0x18aa)
 FLOAT_FIELD("Lifespan",0x18ab)
 out->SetStringField(0x18b4,&node->GetAttribute(ECBase::ECString(L"MaterialObject"),g_emptyString));
 { Gff4::TemplateView t; out->SetDword4Field(out->GetTemplateView(&t)->FindFieldById(0x18c8),(unsigned*)color); }
 unsigned int flip=ParseFlipbookType(&node->GetAttribute(ECBase::ECString(L"FlipbookType"),g_emptyString));
 BYTE_FIELD(0x18ac,flip)
 int rows=((String*)&node->GetAttribute(ECBase::ECString(L"FlipbookRows"),g_emptyString))->WideToLong();
 int cols=((String*)&node->GetAttribute(ECBase::ECString(L"FlipbookColumns"),g_emptyString))->WideToLong();
 BYTE_FIELD(0x18ae,rows)
 BYTE_FIELD(0x18af,cols)
 { float v; Gff4::TemplateView t; out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(0x18ad), &(v=((String*)&node->GetAttribute(ECBase::ECString(L"FramesPerSecond"),g_emptyString))->WideToFloat())); }
 { Gff4::TemplateView t; out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18b0), &(b=((String*)&node->GetAttribute(ECBase::ECString(L"RandomStartFrame"),g_emptyString))->WideToLong()!=0)); }
 { Gff4::TemplateView t; out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18c5), &(b=((String*)&node->GetAttribute(ECBase::ECString(L"HoldLastFrame"),g_emptyString))->WideToLong()!=0)); }
}

