// The original translation unit of the object 0x007F6860..0x007F6A80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "MapLocationConnection.h"

// From src/World/0x007F6860_MapLocationConnection_MapLocationConnection.cpp
// FUNCTION: 0x007F6860
MapLocationConnection::MapLocationConnection()
{
}

// From src/World/0x007F6870_MapLocationConnection_MapLocationConnection.cpp
// FUNCTION: 0x007F6870
MapLocationConnection::MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost)
{
    otherPinIndex = otherPin;
    trailIndex = route;
    this->cost = cost;
}

// From
// src/World/0x007F6890_MapLocationConnection_MapLocationConnection_copy.cpp
// FUNCTION: 0x007F6890
MapLocationConnection::MapLocationConnection(const MapLocationConnection &other)
{
    otherPinIndex = other.otherPinIndex;
    trailIndex = other.trailIndex;
    cost = other.cost;
}

// From src/World/0x007F68C0_MapLocationConnection_MapLocationConnection.cpp
// FUNCTION: 0x007F68C0
MapLocationConnection::~MapLocationConnection()
{
}
