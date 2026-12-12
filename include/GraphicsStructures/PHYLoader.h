#pragma once
// GraphicsStructures::PHYLoader: loads a PHY physics resource; 0xC bytes (the
// part, then the SynchSafePointer holder).
#include "Multithreading/SynchSafePointer.h"
namespace ECBase
{
class ECString;
}

namespace Gff4
{
class StructReader;
}

namespace GraphicsStructures
{
class PHYBuilder;
class ObjectBlueprint;
class PHYLoader
{
  public:
    PHYLoader(Multithreading::SynchSafePointer<ObjectBlueprint> safePointer); // 0x0058BD60 (ret 8: the 8-byte holder,
                                                                              // by value, is its only argument)
    ~PHYLoader();                                                             // 0x0058B9A0
    bool LoadFromResource(const ECBase::ECString *name, int type);            // 0x0058BF00
    bool LoadPHY(void *data, unsigned size, int type);                        // 0x0058BDD0
    bool ReadPHYRoot(Gff4::StructReader *reader);                             // 0x0058BB90
    void ReadPHYNode(Gff4::StructReader *reader);                             // 0x0058BA10
    void ReadPHYCollisionObject(Gff4::StructReader *reader);                  // 0x0058B7E0
    void ReadPHYShape(Gff4::StructReader *reader);                            // 0x00589DB0
    void ReadPHYJoint(Gff4::StructReader *reader);                            // 0x0058A550

    PHYBuilder *part;                                       // +0x0
    Multithreading::SynchSafePointer<ObjectBlueprint> sync; // +0x4
};
} // namespace GraphicsStructures
