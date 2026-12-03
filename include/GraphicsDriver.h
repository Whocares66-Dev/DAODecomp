#pragma once

// Global one-byte client object at +0x110.
class GraphicsDriver
{
  public:
    GraphicsDriver();  // 0x0079AF30 (folded constructor)
    ~GraphicsDriver(); // 0x005BDCF0 (folded destructor)
};
typedef char ClientGraphicsDriver_size[sizeof(GraphicsDriver) == 1 ? 1 : -1];
