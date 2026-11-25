#pragma once
// MapLocation: a pin on a MapObject's map, 0x1CC bytes (MapObject::LoadFromResource 0x007C923F pushes 0x1CC before
// operator new, then the constructor 0x007F7AE0). Only its connection accessors are used so far; the members are
// listed in structs.csv (MapLocation) and move in here with the functions that use them.
class MapLocation {
public:
    unsigned int GetConnectionCount();
    bool GetConnection(unsigned int, void*);
    char pad0[0x1CC];
};
