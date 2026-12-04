#pragma once

#include <stdarg.h>
#include <stddef.h>

class Layout;
class Chunk;
namespace EC
{
class ChunkViewer;
}

class ILayoutPolicy
{
  public:
    virtual ~ILayoutPolicy()
    {
    } // slot 0, 0x005CB830
    __forceinline ILayoutPolicy(int kind = 0) : unk4(kind)
    {
    }
    // the viewer: EC::ChunkViewer::DecideRoomState 0x005D3EB0 passes its this; Decide reads its position (+0x10)
    virtual void Decide(Layout *, EC::ChunkViewer *, Chunk *, int *) = 0;
    static void *__cdecl Create(int kind, ...);
    int unk4; // +0x4 base-of-matched, 2 files; also: int baseUnk4
              // (base-of-matched, 2 files)
};
