#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
// FlatRef carries a separate, abbreviated template-view declaration.
#include "Gff4/FlatRef.h" // verified class header (tools/adopt.py)
struct BufferedString;
extern ECBase::ECString g_emptyString;
struct BufferedString : ECBase::ECString {
  char buffer[0];
  __forceinline BufferedString(const wchar_t *s) : ECBase::ECString(s) {}
  __forceinline operator const ECBase::ECString &() const {
    return (const ECBase::ECString &)*(const ECBase::ECString *)this;
  }
};
template <class T> class WStringMap {
public:
  T *operator[](const ECBase::ECString &);
};
class GraphicsStructures {
public:
  char pad0[0xd4];
  WStringMap<Gff4::FlatRef> nameMap;
  static int __cdecl GetExportValueId(const void *);
  int ParseExportControllerType(void *);
  void ReadXMLExport(XML_Document_Node *, Gff4::FlatRef *);
};
// FUNCTION: 0x005A2580
void GraphicsStructures::ReadXMLExport(XML_Document_Node *node,
                                       Gff4::FlatRef *out) {
  int tvBuf[4];
  unsigned int id;
  ECBase::ECString lower =
      node->GetAttribute(BufferedString(L"ExportName"), g_emptyString)
          .ToLowerAscii();
  *nameMap[lower] = *out;
  out->SetStringField(0x17a4, &lower);

  {
    out->SetDwordField(((Gff4::TemplateView *)out->GetTemplateView(tvBuf))
                           ->FindFieldById(0x185e),
                       &(id = GetExportValueId(&node->GetAttribute(
                             BufferedString(L"TagName"), g_emptyString))));
  }
  {
    out->SetDwordField(
        ((Gff4::TemplateView *)out->GetTemplateView(tvBuf))
            ->FindFieldById(0x17a5),
        &(id = ParseExportControllerType(&node->GetAttribute(
              BufferedString(L"ControllerType"), g_emptyString))));
  }
}
