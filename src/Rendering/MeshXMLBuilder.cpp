#include "GraphicsStructures/MeshXMLBuilder.h"
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
#include <stdlib.h>
#include <wchar.h>
#include "GraphicsStructures/Mesh.h"

static __forceinline void SetOffsetById(Gff4::FlatRef &r,
                                        Gff4::TemplateView &tv, unsigned int id,
                                        unsigned int val) {
  r.SetOffsetField(r.GetTemplateView(&tv)->FindFieldById(id), val);
}

static __forceinline void SetByteById(Gff4::FlatRef &r, Gff4::TemplateView &tv,
                                      unsigned int id, unsigned char val) {
  r.SetByteField(r.GetTemplateView(&tv)->FindFieldById(id), &val);
}

// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t *n) {
  name.Assign(n);
}

// FUNCTION: 0x0057F620
void GraphicsStructures::MeshXMLBuilder::SetVersion(int value) {
  version = value;
}

// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(
    const wchar_t **attributes) {
  int i = 0;
  if (attributes[0] == 0)
    return;
  do {
    if (_wcsicmp(attributes[i], L"Name") == 0)
      SetName(attributes[i + 1]);
    else if (_wcsicmp(attributes[i], L"Version") == 0)
      SetVersion(_wtoi(attributes[i + 1]));
    i += 2;
  } while (attributes[i] != 0);
}

// FUNCTION: 0x0057FF30
GraphicsStructures::MeshXMLBuilder::~MeshXMLBuilder() {
  for (std::vector<MeshChunkXMLBuilder *>::const_iterator it = chunks.begin();
       it != chunks.end(); ++it)
    delete *it;
}

// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(
    MeshChunkXMLBuilder *chunkBuilder) {
  chunks.push_back(chunkBuilder);
}

// FUNCTION: 0x00580B30
void GraphicsStructures::MeshXMLBuilder::WriteVertexAndIndexData(int a1, int a2,
                                                                 int a3, int a4,
                                                                 bool flag) {
  Gff4::TemplateView tv;
  Gff4::FlatRef *r = &flatRef40;
  Gff4::FlatFile *file = r->file;
  SetOffsetById(*r, tv, 0x1f56,
                file->AppendByteArray((unsigned int)a3, (const void *)a1));
  SetByteById(*r, tv, 0x1f61, (unsigned char)flag);
  const void *indices = (const void *)a2;
  if ((unsigned int)a4 > 0) {
    Gff4::FlatFile *file2 = r->file;
    SetOffsetById(*r, tv, 0x1f57,
                  file2->AppendByteArray((unsigned int)a4, indices));
  }
}

// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(
    const Multithreading::SynchSafePointer<Graphics::Model> &modelPointer,
    Gff4::FlatRef flatRef)
    : XMLBuilder((unk4 = 1, *this)), model(modelPointer), flatRef40(flatRef) {}

// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<Graphics::Model>
GraphicsStructures::MeshXMLBuilder::TakeModel() {
  Multithreading::SynchSafePointer<Graphics::Model> result(model);
  model = static_cast<Graphics::Model *>(0);
  return result;
}

// FUNCTION: 0x005815E0
void GraphicsStructures::MeshXMLBuilder::WriteIndexFormat() {
  unsigned int buffer[5];
  flatRef40.SetStringField(2, &name);
  buffer[0] = reinterpret_cast<Mesh *>(model.Get())->unk34;
  flatRef40.SetDwordField(
      flatRef40.GetTemplateView(&buffer[1])->FindFieldById(0x1f60), &buffer[0]);
}
