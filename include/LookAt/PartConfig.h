#pragma once

#include <math.h>
#include <C2DASource.h>

namespace LookAt {
class PartConfig {
public:
    void Load(C2DASource* gdaTable, unsigned int rowId);
    int centreRow;  // +0x0 used, 1 files [thin]; also: unsigned int centreRow (structs.csv, 1 files)
    int upRow;  // +0x4 used, 1 files [thin]; also: unsigned int upRow (structs.csv, 1 files)
    int downRow;  // +0x8 used, 1 files [thin]; also: unsigned int downRow (structs.csv, 1 files)
    float minAnimYaw;  // +0xC structs.csv, 1 files [thin]
    float maxAnimYaw;  // +0x10 structs.csv, 1 files [thin]
    float minAnimPitch;  // +0x14 structs.csv, 1 files [thin]
    float maxAnimPitch;  // +0x18 structs.csv, 1 files [thin]
    float maxAllowedYaw;  // +0x1C structs.csv, 1 files [thin]
    float maxAllowedPitch;  // +0x20 structs.csv, 1 files [thin]
    float minSpeed;  // +0x24 used, 3 files
    float maxSpeed;  // +0x28 used, 3 files
    float slowCos;  // +0x2C structs.csv, 1 files [thin]
    float fastCos;  // +0x30 structs.csv, 1 files [thin]
};
}
