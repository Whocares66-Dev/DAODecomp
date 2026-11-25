#pragma once
// GraphicsStructures::PHYLoader: loads a PHY physics resource; 0xC bytes (the part, then the SynchSafePointer holder).
#include "Multithreading/SynchSafePointer.h"

namespace GraphicsStructures {
class PHYLoaderPart;
class PHYLoader {
public:
    PHYLoader(Multithreading::SynchSafePointer<int> safePointer);  // 0x0058BD60 (ret 8: the 8-byte holder, by value, is its only argument)
    ~PHYLoader();  // 0x0058B9A0
    bool LoadFromResource(const void* name, int unused);  // 0x0058BF00
    bool LoadPHY(void* data, unsigned size, int type);  // 0x0058BDD0

    PHYLoaderPart* part;  // +0x0
    Multithreading::SynchSafePointer<int> sync;  // +0x4
};
}
