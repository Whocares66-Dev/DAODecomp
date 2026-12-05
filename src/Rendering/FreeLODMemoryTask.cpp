// The original translation unit of the object 0x005D1FA0..0x005D1FF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "CRoom.h"
#include "FreeLODMemoryTask.h"
#include "ECMemory/Pools.h"

// FUNCTION: 0x005D1FA0
void CRoom::SetModelHandle(unsigned int index, Graphics::IBaseObject *value)
{
    modelHandles[index] = value;
}

// From src/Rendering/0x005D1FC0_FreeLODMemoryTask_Execute.cpp
// FUNCTION: 0x005D1FC0
int FreeLODMemoryTask::Execute(float unused)
{
    ECMemory::FreeSubPool((unsigned int)this->poolA);
    ECMemory::FreeSubPool((unsigned int)this->poolB);
    delete this;
    return 3;
}

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b) : Multithreading::Task(7)
{
    poolA = (void *)b;
    poolB = (void *)a;
}
