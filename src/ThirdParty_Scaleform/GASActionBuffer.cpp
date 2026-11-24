#include "../../include/GASActionBuffer.h"
#include "../../include/GASGlobalContext.h"

// From src/ThirdParty_Scaleform/0x00937660_FUN_00937660.cpp
// FUNCTION: 0x00937660
GASActionBuffer::GASActionBuffer(GASStringContext* context, GASActionBufferData* data) throw()
{
    if (data)
        data->pRefCountImpl->pAddRef(data);
    unk10 = data;
    GASGlobalContext* global = context->global;
    const M10& string = global->m10;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    GASStringNode* node = string.node;
    unk20.node = node;
    ++node->refCount;
    unk24 = -1;
}
