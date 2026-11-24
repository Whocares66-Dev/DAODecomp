#include "Gff4/BlockRef.h"
#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CClientExoApp.h"
// Candidate for 0x00799B90 CCTriggerAudioVolume::WriteSoundListToSave.

extern unsigned int DAT_00c34aa0;

// FUNCTION: 0x00799B90
void CCTriggerAudioVolume::WriteSoundListToSave(void* blockRef)
{
    Gff4::BlockRef list;
    int elem[3];
    unsigned int index;

    ((Gff4::BlockRef*)blockRef)->GetStructListField(&list, 0x3eef);
    if (list.block != 0) {
        list.ResizeList(sounds.Size());
        index = 0;
        if (sounds.Size() > 0) {
            do {
                list.GetStructListElement(elem, index);
                unsigned int* p;
                if (index >= sounds.Size()) {
                    p = &DAT_00c34aa0;
                } else {
                    p = sounds.Data() + index;
                }
                CCSoundObject* obj = g_clientExoApp->GetSoundObjectById(*p);
                if (obj != 0) {
                    obj->SaveToStruct(elem);
                }
                index = index + 1;
            } while (index < sounds.Size());
        }
    }
}
