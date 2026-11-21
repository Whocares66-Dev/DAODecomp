#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace std { class wstring { public: char pad[28]; wstring(const wchar_t*); ~wstring(); }; }
class String { public: std::wstring ToLowerAscii(); };
extern String g_emptyString;
namespace Gff4 {

class FlatRef { public: int a,b,c; void* GetTemplateView(void*); void SetStringField(unsigned int, void*); void SetDwordField(void*, const unsigned int*); };
}
template<class T> class WStringMap { public: T* operator[](const std::wstring&); };
class XML_Document_Node { public: String& GetAttribute(const std::wstring&, String&); };
class GraphicsStructures { public: char pad0[0xd4]; WStringMap<Gff4::FlatRef> nameMap; static int __cdecl GetExportValueId(const void*); int ParseExportControllerType(void*); void ReadXMLExport(XML_Document_Node*, Gff4::FlatRef*); };
// FUNCTION: 0x005A2580
void GraphicsStructures::ReadXMLExport(XML_Document_Node* node, Gff4::FlatRef* out) {
 int tvBuf[4]; unsigned int id;
 std::wstring lower = node->GetAttribute(L"ExportName", g_emptyString).ToLowerAscii();
 *nameMap[lower] = *out;
 out->SetStringField(0x17a4, &lower);

 { out->SetDwordField(((Gff4::TemplateView*)out->GetTemplateView(tvBuf))->FindFieldById(0x185e), &(id = GetExportValueId(&node->GetAttribute(L"TagName", g_emptyString)))); }
 { out->SetDwordField(((Gff4::TemplateView*)out->GetTemplateView(tvBuf))->FindFieldById(0x17a5), &(id = ParseExportControllerType(&node->GetAttribute(L"ControllerType", g_emptyString)))); }
}





