#include "GraphicsStructures/SplatObject.h"
#include "Graphics/MaterialObjectManager.h" // verified class header (tools/adopt.py)

#include <vector>

namespace Renderer {
struct VertexStream {
  unsigned int index, unk4, unk8, unkC;
};
} // namespace Renderer

template <> std::vector<Renderer::VertexStream>::vector(size_type);
template <>
void std::vector<Renderer::VertexStream>::push_back(
    const Renderer::VertexStream &);
template <>
__declspec(nothrow) void std::vector<Renderer::VertexStream>::_Tidy();

namespace Graphics {}

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
  SplatObjectVertexPool(unsigned int, unsigned int, unsigned int);
  int pad[9];
  int unk24;
  void *unk28;
  int rest[15];
};
} // namespace GraphicsStructures

namespace Graphics {
class GraphicsDriver {
public:
  virtual void v00();
  virtual void v04();
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1c();
  virtual void v20();
  virtual void v24();
  virtual void v28();
  virtual void v2c();
  virtual void v30();
  virtual void v34();
  virtual void v38();
  virtual void v3c();
  virtual void v40();
  virtual void v44();
  virtual void v48();
  virtual void v4c();
  virtual void v50();
  virtual void v54();
  virtual void v58();
  virtual void v5c();
  virtual void *CreateIndexedBatch(void *,
                                   std::vector<Renderer::VertexStream> *,
                                   unsigned int, int, int, int, int,
                                   GraphicsStructures::VertexElement *,
                                   unsigned int, int, int);
};
} // namespace Graphics

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
  static D3DGraphicsDriverManager *Get();
  virtual void v00();
  virtual void v04();
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual Graphics::GraphicsDriver *GetCurrentDriver();
};
} // namespace D3DDriver

namespace D3DDriver {
unsigned int GetVertexElementTypeSize(int);
}

// From src/Rendering/0x00541BD0_GraphicsStructures_SplatObject_SplatObject.cpp
// FUNCTION: 0x00541BD0
GraphicsStructures::SplatObject::SplatObject(int unused, unsigned int w,
                                             unsigned int h, unsigned int d,
                                             void *vec4)
    : arr(0) {
  const int *v = (const int *)vec4;
  colourMultiplier[0] = v[0];
  colourMultiplier[1] = v[1];
  colourMultiplier[2] = v[2];
  colourMultiplier[3] = v[3];
  Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
  materialInstance = mgr->CreateInstance((void *)unused);
  vertexPool = new SplatObjectVertexPool((volatile unsigned int &)w,
                                         (volatile unsigned int &)h,
                                         (volatile unsigned int &)d);
  Renderer::VertexStream stride;
  stride.index = vertexPool->unk24;
  stride.unk4 = 0;
  stride.unk8 = 0;
  stride.unkC = 32;
  std::vector<Renderer::VertexStream> verts(0);
  verts.push_back(stride);
  VertexElement elems[4];
  elems[0].stream = 0;
  elems[0].unk8 = 2;
  elems[0].usage = 0;
  elems[0].usageIndex = 0;
  elems[0].unk14 = 0;
  elems[1].stream = 0;
  elems[1].unk8 = 3;
  elems[1].usage = 5;
  elems[1].usageIndex = 0;
  elems[1].unk14 = 0;
  elems[1].unk4 = D3DDriver::GetVertexElementTypeSize(2);
  elems[2].stream = 0;
  elems[2].unk8 = 4;
  elems[2].usage = 10;
  elems[2].usageIndex = 0;
  elems[2].unk14 = 0;
  elems[2].unk4 =
      elems[1].unk4 + D3DDriver::GetVertexElementTypeSize(elems[1].unk8);
  elems[3].stream = -1;
  Graphics::GraphicsDriver *driver =
      D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
  void *indices = vertexPool->unk28;
  unk4 = driver->CreateIndexedBatch(indices, &verts, (w - 1) * (h - 1) * d * 6,
                                    0, 0, 0, 0, elems, w * h * d, 0, 1);
}
