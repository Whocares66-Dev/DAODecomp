#include "EC/ChunkManager.h"

// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : mutex4B0(true, 0), field4D0(0), scene(0), listener4E4(0), viewers(0), field4F8(0),
      f508(0), f50C(0), flag510(false), field520(0, 0, 0), layoutChunk(0), f534(0), scene538(0), speedTreeWind(0),
      f540(0), streamPoint(0, 0, 0), useViewers(true), f561(false), field570(0, 0, 0), f580(false), f581(false),
      f582(0), f583(false), f584(false)
{
}