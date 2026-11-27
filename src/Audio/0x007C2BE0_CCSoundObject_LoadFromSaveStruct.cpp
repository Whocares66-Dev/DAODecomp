#include "CCSoundObject.h"
#include "Gff4/BlockRef.h"
#include "CClientExoApp.h"
#include "CCModule.h"

// FUNCTION: 0x007C2BE0
int CCSoundObject::LoadFromSaveStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = static_cast<Gff4::BlockRef*>(saveStruct);
    int ok = CCObject::LoadFromStruct(blk);

    ok |= 1;
    saveStruct = 0;
    tagText = blk->GetStringById(0x4204, &saveStruct);
    saveStruct = 0;
    active = blk->GetRawDword(0x4205, reinterpret_cast<unsigned int*>(&saveStruct)) != 0;
    saveStruct = 0;
    sound = blk->GetStringById(0x4206, &saveStruct);
    saveStruct = 0;
    position.x = blk->GetFloat(0x4207, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    position.y = blk->GetFloat(0x4208, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    position.z = blk->GetFloat(0x4209, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.x = blk->GetFloat(0x420a, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.y = blk->GetFloat(0x420b, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.z = blk->GetFloat(0x420c, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.w = blk->GetFloat(0x420d, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    volume = blk->GetFloat(0x420e, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    pitch = blk->GetFloat(0x420f, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    fadeInMs = blk->GetRawDword(0x4210, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    fadeOutMs = blk->GetRawDword(0x4211, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    maxDistanceMult = blk->GetFloat(0x4212, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneInside = blk->GetFloat(0x4213, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneOutside = blk->GetFloat(0x4214, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneVolume = blk->GetFloat(0x4215, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    priority = blk->GetRawDword(0x4216, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    occludable = blk->GetRawDword(0x4217, reinterpret_cast<unsigned int*>(&saveStruct)) != 0;
    int g = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, g);
    return ok;
}
