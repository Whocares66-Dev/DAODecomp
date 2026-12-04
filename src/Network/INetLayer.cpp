#include "INetLayer.h"

// From src/Network/0x00A32B20_INetLayer_INetLayer.cpp
// FUNCTION: 0x00A32B20
inline __declspec(noinline) INetLayer::~INetLayer()
{
}

void dao_emit_INetLayer_dtor(INetLayer *p)
{
    p->INetLayer::~INetLayer();
}
