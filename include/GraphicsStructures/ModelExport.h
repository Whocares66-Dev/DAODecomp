#pragma once
#include "ECBase/ECString.h"

namespace GraphicsStructures
{
// One model export (0x28 bytes, structs.csv: 0x0056735A add esi,0x28 over
// ObjectBlueprint+0x80; BuildExportValues divides by 0x28 at 0x005665D5).
struct ModelExport
{
    ECBase::ECString name;   // +0x00 (0x00567355 destroys it first, 0x004C0DB0)
    int controllerType;      // +0x1C (0x005666A8)
    int variableType;        // +0x20 (0x005666C2)
    unsigned int valueIndex; // +0x24 (0x00566663)
};
} // namespace GraphicsStructures
