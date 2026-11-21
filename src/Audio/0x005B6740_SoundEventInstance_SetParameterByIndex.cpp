#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char SetParameterByIndex(int index, const void* info);
};

// FUNCTION: 0x005B6740
unsigned char SoundEventInstance::SetParameterByIndex(int index, const void* info)
{
    unsigned char r = 0;
    if (content != 0)
        r = content->SetParameterByIndex(index, info);
    return r;
}
