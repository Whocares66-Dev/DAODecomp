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
} // namespace GraphicsStructures
