#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054F630
bool GraphicsStructures::Object::IsInScene(void* scene)
{
    return scene == this->scene;
}
