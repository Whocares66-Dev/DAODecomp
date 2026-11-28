#pragma once

class MapLocationConnection
{
  public:
    virtual ~MapLocationConnection(); // slot 0, 0x007F6930
    MapLocationConnection();
    MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost);
    MapLocationConnection(const MapLocationConnection &other);
    unsigned int otherPinIndex; // +0x4 own, 3 files; also: int[3] data (used, 2
                                // files), int unk4 (used, 1 files), unsigned int
                                // trailIndex (used, 1 files)
    unsigned int trailIndex;    // +0x8 own, 3 files; also: int unk8 (used, 1 files), unsigned
                                // int cost (used, 1 files), ? trailIndex (used, 3 files)
    unsigned int cost;          // +0xC own, 3 files; also: int unkC (used, 1 files),
                                // unsigned int otherPinIndex, trailIndex, cost (used, 1
                                // files), int unk04, unk08, unk0C (used, 1 files)
};
