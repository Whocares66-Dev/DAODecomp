#pragma once

namespace GraphicsStructures
{
class VertexElement
{
  public:
    VertexElement();
    VertexElement &operator=(const VertexElement &source);
    int stream;
    int offset;
    int type;
    int usage;
    int usageIndex;
    int method;
};
} // namespace GraphicsStructures
