#pragma once

class MapLocationConnection
{
  public:
    virtual ~MapLocationConnection(); // slot 0, 0x007F6930
    MapLocationConnection();
    MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost);
    MapLocationConnection(const MapLocationConnection &other);
    unsigned int otherPinIndex; // +0x4
    unsigned int trailIndex;    // +0x8
    unsigned int cost;          // +0xC
};
