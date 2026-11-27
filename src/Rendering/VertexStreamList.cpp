#include "Renderer/VertexStreamList.h"

template <>
void std::vector<Renderer::VertexStreamEntry>::push_back(
    const Renderer::VertexStreamEntry &);

// FUNCTION: 0x0053BBE0
void Renderer::VertexStreamList::AddStream(unsigned int stream,
                                           unsigned int stride, void *streams) {
  VertexStreamEntry entry;
  entry.stream = reinterpret_cast<void *>(stream);
  entry.stride = stride;
  entry.offset = 0;
  entry.unk8 = 0;
  static_cast<ECBase::ECDynArray<VertexStreamEntry> *>(streams)->push_back(
      entry);
}
