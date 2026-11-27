#include <vector>
#include "Gff4/FlatRef.h"         // verified class header (tools/adopt.py)
#include "Physics/MemoryStream.h" // verified class header (tools/adopt.py)

// FlatRef.h omits FlatFile::AppendByteArray. Bind to its existing member
// symbol.
#pragma warning(disable : 4483)
extern "C" unsigned int __cdecl
__identifier("?AppendByteArray@FlatFile@Gff4@@QAEIIPBX@Z")(Gff4::FlatFile *,
                                                           unsigned int,
                                                           const void *);
typedef unsigned int(__thiscall *AppendByteArrayFn)(Gff4::FlatFile *,
                                                    unsigned int, const void *);

class GraphicsStructures {
public:
  float position[3];
  float texcoord[4];
  unsigned int colour;
  char pad0[0x5c - 0x20];
  std::vector<unsigned int> vecA;
  std::vector<unsigned int> vecB;
  char pad1[0x9c - 0x7c];
  bool flagA;
  bool flagB;

  Physics::MemoryStream *CookPHYMeshShape(void *vertices, void *indices,
                                          bool convex, int heightFieldAxis,
                                          float heightFieldExtent);
  void StorePHYMeshShapeCookedData(void *node, Gff4::FlatRef *out);
};

// FUNCTION: 0x0059DBB0
void GraphicsStructures::StorePHYMeshShapeCookedData(void *node,
                                                     Gff4::FlatRef *out) {
  if (flagB && flagA) {
    Physics::MemoryStream *s = CookPHYMeshShape(&vecA, &vecB, true, 0, 0.0f);
    if (s) {
      Physics::MemoryReadStream rs = s->MakeReadStream();
      Gff4::FlatFile *f = out->file;
      AppendByteArrayFn append = reinterpret_cast<AppendByteArrayFn>(
          &__identifier("?AppendByteArray@FlatFile@Gff4@@QAEIIPBX@Z"));
      unsigned int offset = append(f, rs.length, rs.data);
      out->SetOffsetFieldById(0x17bd, offset);
      delete s;
    }
  }
  vecA.clear();
  vecB.clear();
  flagA = false;
  flagB = false;
}
