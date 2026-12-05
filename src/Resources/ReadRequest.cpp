#include "PCH/ResourcesPCH.h"
#include "ECResMan/ReadRequest.h"

// From src/Resources/0x004C4DE0_ECResMan_ReadRequest_ReadRequest.cpp
// FUNCTION: 0x004C4DE0
ECResMan::ReadRequest::ReadRequest(void *resource) : mutex(true, 9)
{
    this->resource = resource;
    this->status = 0;
}
