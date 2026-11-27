#pragma once
// Drafted by tools/gen_headers.py for
// GraphicsStructures::SplatObjectVertexPool: verify and fix; every line is from
// what matched files prove. sizeof 0x68 (structs.csv / matched files), 0
// virtual slots own, 3 overrides.
#include "GraphicsStructures/VertexPool.h"
#include <map>
#include <stddef.h>

namespace GraphicsStructures {
class SplatObjectVertexPool : public GraphicsStructures::VertexPool {
public:
  virtual ~SplatObjectVertexPool();        // override slot 0, 0x00562DE0
  virtual void Lock();                     // override slot 1, 0x005624D0
  virtual bool Unlock();                   // override slot 2, 0x00562640
  void *AllocateSlot(unsigned int *outId); // 0x00562B40
  unsigned int GetFirstIndex();            // 0x005626A0
  unsigned int GetFirstVertex();           // 0x00562680
  unsigned int GetIndexCount();            // 0x005626B0
  unsigned int GetVertexCount();           // 0x00562690
  void ReleaseSlot(unsigned int id);       // 0x00562DB0
  void SetSlotColor(unsigned int id, unsigned int argb,
                    float frame); // 0x00562C90
  SplatObjectVertexPool(unsigned int columns, unsigned int rows,
                        unsigned int slots); // 0x00562760

  unsigned int unk34;                   // +0x34
  unsigned int unk38;                   // +0x38
  unsigned int unk3C;                   // +0x3C
  unsigned int unk40;                   // +0x40
  unsigned int unk44;                   // +0x44
  unsigned int unk48;                   // +0x48
  std::map<unsigned int, void *> unk4C; // +0x4C
  unsigned int unk58;                   // +0x58
  unsigned int unk5C;                   // +0x5C
  int unk60;                            // +0x60
  unsigned char *unk64;                 // +0x64
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk34
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk34) == 0x34 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk38
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk38) == 0x38 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk3C
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk3C) == 0x3C ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk40
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk40) == 0x40 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk44
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk44) == 0x44 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk48
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk48) == 0x48 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk4C
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk4C) == 0x4C ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk58
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk58) == 0x58 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk5C
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk5C) == 0x5C ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk60
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk60) == 0x60 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_off_unk64
    [offsetof(GraphicsStructures::SplatObjectVertexPool, unk64) == 0x64 ? 1
                                                                        : -1];
typedef char GraphicsStructures__SplatObjectVertexPool_size
    [sizeof(GraphicsStructures::SplatObjectVertexPool) == 0x68 ? 1 : -1];
