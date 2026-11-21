#include "../../include/CutscenePlayer/BindRecord.h"

// From src/Conversation/0x007D7080_CutscenePlayer_BindRecord_BindRecord.cpp
// FUNCTION: 0x007D7080
CutscenePlayer::BindRecord::BindRecord(const BindRecord* src)
    : objectId(src->objectId), position(src->position), facing(src->facing),
      finalPos(src->finalPos), finalOri(src->finalOri), putBack(src->putBack),
      animationTreeNames(src->animationTreeNames)
{
}

// From src/Conversation/0x007D7100_CutscenePlayer_BindRecord_operator.cpp
// FUNCTION: 0x007D7100
void* CutscenePlayer::BindRecord::operator=(void* src)
{
    unsigned char* s = (unsigned char*)src;
    objectId = *(unsigned*)s;
    position[0] = *(float*)(s + 4);
    position[1] = *(float*)(s + 8);
    position[2] = *(float*)(s + 0xc);
    facing[0] = *(float*)(s + 0x10);
    facing[1] = *(float*)(s + 0x14);
    facing[2] = *(float*)(s + 0x18);
    finalPos[0] = *(float*)(s + 0x1c);
    finalPos[1] = *(float*)(s + 0x20);
    finalPos[2] = *(float*)(s + 0x24);
    finalOri.x = *(float*)(s + 0x28);
    finalOri.y = *(float*)(s + 0x2c);
    finalOri.z = *(float*)(s + 0x30);
    finalOri.w = *(float*)(s + 0x34);
    putBack = *(bool*)(s + 0x38);
    animationTreeNames.operator=(s + 0x3c);
    return this;
}

