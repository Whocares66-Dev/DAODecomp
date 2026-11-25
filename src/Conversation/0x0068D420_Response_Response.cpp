#include "Response.h"

// Response declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x0068D420 Response::~Response
void EmitResponseDestructor(Response* object)
{
    object->Response::~Response();
}
