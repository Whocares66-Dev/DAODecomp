#pragma once

class MapTrailPoint {
public:
    virtual ~MapTrailPoint();  // slot 0, 0x007C54F0
    MapTrailPoint();
    void LoadFromResource(void* resourceStruct);
    float x;  // +0x4 own, 6 files; also: int[2] data (used, 1 files), ? x (used, 4 files), ? d (used, 1 files)
    float y;  // +0x8 own, 6 files; also: int unk04, unk08 (used, 1 files), int x, y, z (used, 1 files), ? y (used, 4 files)
};
