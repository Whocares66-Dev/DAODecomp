#include "XML_Document_Node.h"
#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include <windows.h>

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLAgeMap(void *xmlNode, void *flatRef);
}

// FUNCTION: 0x00597F60
void __stdcall GraphicsStructures::ReadXMLAgeMap(void *xmlNode, void *flatRef) {
  int tmp[4];
  Gff4::FlatRef *flat = (Gff4::FlatRef *)flatRef;
  // One full expression, as the original: the literal's temporary string lives
  // until SetDwordField has returned.
  flat->SetDwordField(
      ((Gff4::TemplateView *)flat->GetTemplateView(tmp))->FindFieldById(0x1797),
      (unsigned int *)&(
          xmlNode = (void *)((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                                 ->GetAttribute(L"Count", g_emptyString))
                        ->WideToLong()));
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLReflectionMap(void *node, void *out);
}

namespace GraphicsStructures {
void __stdcall WriteVertexDeclaratorElement(VertexElement *element,
                                            Gff4::FlatRef *ref);
}
// FUNCTION: 0x00598ED0
void __stdcall GraphicsStructures::WriteVertexDeclaratorElement(
    VertexElement *e, Gff4::FlatRef *ref) {
  Gff4::TemplateView buf;
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5a),
                     reinterpret_cast<unsigned int *>(&e->stream));
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5b),
                     reinterpret_cast<unsigned int *>(&e->unk4));
  unsigned int v = e->unk8;
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5c), &v);
  v = e->usage;
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5d), &v);
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5e),
                     reinterpret_cast<unsigned int *>(&e->usageIndex));
  ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5f),
                     reinterpret_cast<unsigned int *>(&e->unk14));
}

// FUNCTION: 0x0059FA80
void __stdcall GraphicsStructures::ReadXMLReflectionMap(void *node, void *out) {
  ((Gff4::FlatRef *)out)
      ->SetStringField(
          0xc20,
          &((XML_Document_Node *)node)->GetAttribute("ResName", g_emptyString));
}

// Candidate for 0x005A20C0 GraphicsStructures::ReadXMLNodeEmitterGroup.

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {

// FUNCTION: 0x005A20C0
void __stdcall ReadXMLNodeEmitterGroup(void *node, void *out) {
  XML_Document_Node *n = (XML_Document_Node *)node;
  Gff4::FlatRef *ref = (Gff4::FlatRef *)out;
  {
    ref->SetStringField(0x1770, (&n->GetAttribute(L"Name", g_emptyString)));
  }
  {
    ref->SetStringField(0x1771,
                        (&n->GetAttribute(L"MaterialObject", g_emptyString)));
  }
}

} // namespace GraphicsStructures

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLNodeTerrain(void *node, void *out);
}

// FUNCTION: 0x005A2360
void __stdcall GraphicsStructures::ReadXMLNodeTerrain(void *node, void *out) {
  XML_Document_Node *n = (XML_Document_Node *)node;
  Gff4::FlatRef *f = (Gff4::FlatRef *)out;
  {
    f->SetStringField(6000, &n->GetAttribute(L"Name", g_emptyString));
  }
  {
    f->SetStringField(0x1774, &n->GetAttribute(L"ID", g_emptyString));
  }
  {
    f->SetStringField(0x1771,
                      &n->GetAttribute(L"MaterialObject", g_emptyString));
  }
  {
    f->SetStringField(0x1772,
                      &n->GetAttribute(L"MaterialLibrary", g_emptyString));
  }
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLAttribute(void *node, void *out);
}

// FUNCTION: 0x005A24B0
void __stdcall GraphicsStructures::ReadXMLAttribute(void *node, void *out) {
  {
    ((Gff4::FlatRef *)out)
        ->SetStringField(
            0x17a1, (&((XML_Document_Node *)node)
                          ->GetAttribute(L"AttributeName", g_emptyString)));
  }
  {
    ((Gff4::FlatRef *)out)
        ->SetStringField(0x17a2,
                         (&((XML_Document_Node *)node)
                               ->GetAttribute(L"SourceName", g_emptyString)));
  }
}
