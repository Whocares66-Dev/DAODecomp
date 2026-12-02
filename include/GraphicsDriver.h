#pragma once

// Global one-byte client object at +0x110.
class GraphicsDriver
{
  public:
    GraphicsDriver(); // 0x0079AF30 (folded constructor)
};
typedef char ClientGraphicsDriver_size[sizeof(GraphicsDriver) == 1 ? 1 : -1];
