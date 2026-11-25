#include "AnimBase.h"
#include "Graphics/IBaseObject.h"

// FUNCTION: 0x00A5CB30
void AnimBase::CallModelSlot37(Graphics::IBaseObject* model, int arg)
{
    if (model != 0) {
        model->SetRoom((void*)arg);
    }
}
