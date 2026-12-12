#pragma once

namespace GraphicsStructures
{
class VertexElement
{
  public:
    VertexElement();
    VertexElement &operator=(const VertexElement &source);
    unsigned int stream;
    unsigned int offset;
    int type;
    int usage;
    unsigned int usageIndex;
    unsigned int method;
};

unsigned int __cdecl GetVertexStride(VertexElement *elements);                                   // 0x0053AFF0
VertexElement *__cdecl GroupVertexElementsByStream(VertexElement *elements, unsigned int count); // 0x0053B750
} // namespace GraphicsStructures
