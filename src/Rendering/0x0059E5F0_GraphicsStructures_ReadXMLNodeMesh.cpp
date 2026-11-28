#include <stdlib.h>
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "XML_Document_Node.h"

// These vector members are compiled separately in the executable.
template <> std::vector<unsigned int>::vector(unsigned int);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> void std::vector<unsigned int>::_Tidy() throw();
// This caller checks the raw-pointer iterator bounds before taking element
// zero.
__forceinline unsigned int *UIntArrayFirst(std::vector<unsigned int> &values) {
  unsigned int *p = ((unsigned int **)&values)[1];
  if (p > ((unsigned int **)&values)[2])
    _invalid_parameter_noinfo();
  if (p >= ((unsigned int **)&values)[2])
    _invalid_parameter_noinfo();
  return p;
}
class String : public ECBase::ECString {
public:
  __forceinline String(const wchar_t *s) : ECBase::ECString(s) {}
  __forceinline String(const char *s) : ECBase::ECString(s) {}
  long WideToLongSigned();
  __forceinline ECBase::ECString &AsDefault() { return *this; }
};
extern ECBase::ECString g_emptyString;
class GraphicsStructures {
public:
  void ReadXMLNodeMesh(XML_Document_Node *, Gff4::FlatRef *, bool);
  void ParseVector4Text(const ECBase::ECString &, float *);
};
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value) {
  if (field)
    *(unsigned char *)GetFieldPtr(field) = *value;
}
// FUNCTION: 0x0059E5F0
void GraphicsStructures::ReadXMLNodeMesh(XML_Document_Node *node,
                                         Gff4::FlatRef *out, bool flag) {
  out->SetStringField(6000,
                      &node->GetAttribute(String(L"Name"), g_emptyString));
  if (!flag)
    return;
  ECBase::ECString *bones =
      &node->GetAttribute(String(L"BonesUsed"), g_emptyString);
  if (!bones->empty()) {
    wchar_t *cursor = const_cast<wchar_t *>(bones->c_str());
    std::vector<unsigned> values(0);
    while (*cursor) {
      unsigned v = wcstol(cursor, &cursor, 10);
      values.push_back(v);
    }
    unsigned offset = out->file->AppendUIntArray(
        values.size(), values.size() > 0 ? UIntArrayFirst(values) : 0);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x186f), offset);
  }
  ECBase::ECString mesh(node->GetAttribute(String(L"MeshName"), g_emptyString));
  if (mesh.length() > 0)
    out->SetStringField(0x18a3, &mesh);
  out->SetStringField(
      0x1776, &node->GetAttribute(String(L"MeshGroupName"), g_emptyString));
  out->SetStringField(0x1774,
                      &node->GetAttribute(String(L"ID"), g_emptyString));
  out->SetStringField(
      0x1771, &node->GetAttribute(String(L"MaterialObject"), g_emptyString));
  out->SetStringField(
      0x1772, &node->GetAttribute(String(L"MaterialLibrary"), g_emptyString));
  out->SetByteFieldById(0x1820, node->GetAttribute(String(L"CastRuntimeShadow"),
                                                   String("1").AsDefault())
                                        .WideToLongSigned() != 0);
  out->SetByteFieldById(0x1821, node->GetAttribute(String(L"CastBakedShadow"),
                                                   String("1").AsDefault())
                                        .WideToLongSigned() != 0);
  out->SetByteFieldById(0x18a0,
                        node->GetAttribute(String(L"ReceiveRuntimeShadow"),
                                           String("1").AsDefault())
                                .WideToLongSigned() != 0);
  out->SetByteFieldById(
      0x189d,
      node->GetAttribute(String(L"ReceiveBakedShadow"), String("1").AsDefault())
              .WideToLongSigned() != 0);
  out->SetByteFieldById(0x1831, ((ECBase::ECString *)&node->GetAttribute(
                                     String(L"CutAway"), g_emptyString))
                                        ->WideToLongSigned() != 0);
  out->SetByteFieldById(0x1832, ((ECBase::ECString *)&node->GetAttribute(
                                     String(L"PunchThrough"), g_emptyString))
                                        ->WideToLongSigned() != 0);
  out->SetByteFieldById(0x18c4,
                        ((ECBase::ECString *)&node->GetAttribute(
                             String(L"UseVariationTint"), g_emptyString))
                                ->WideToLongSigned() != 0);
  out->SetByteFieldById(0x18ca, ((ECBase::ECString *)&node->GetAttribute(
                                     String(L"DefaultHidden"), g_emptyString))
                                        ->WideToLongSigned() != 0);
  bool value =
      node->GetAttribute(String(L"IsVFXMesh"), String(L"0").AsDefault())
          .WideToLongSigned() != 0;
  if (value > 0) {
    float color[4] = {0.0, 0.0, 0.0, 0.0};
    ParseVector4Text(node->GetAttribute(String(L"MaterialColor"),
                                        String("1 1 1 1").AsDefault()),
                     color);
    out->SetDword4Field(out->GetTemplateView().FindFieldById(0x18bf),
                        (unsigned *)color);
  }
  out->SetByteField(out->GetTemplateView().FindFieldById(0x18be),
                    (const unsigned char *)&value);
}
