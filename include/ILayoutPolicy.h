#pragma once

#include <stdarg.h>
#include <stddef.h>

class IRoomLayout;
namespace EC
{
class ChunkManager;
class ChunkViewer;
} // namespace EC

class ILayoutPolicy
{
  public:
    virtual ~ILayoutPolicy()
    {
    } // slot 0, 0x005CB830
    ILayoutPolicy(int kind = 0) : kind(kind)
    {
    }
    // the viewer: EC::ChunkViewer::DecideRoomState 0x005D3EB0 passes its this; Decide reads its position (+0x10)
    virtual void Decide(EC::ChunkManager *, EC::ChunkViewer *, IRoomLayout *, int *) = 0;
    static ILayoutPolicy *__cdecl Create(int kind, ...);
    int kind; // +0x4: 0 in CFixedPolicy, 2 in CCameraFixedPolicy, 4 in IndoorStreamPolicy (their constructors)
};
