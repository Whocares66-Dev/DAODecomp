// Candidate for 0x00799B90 CCTriggerAudioVolume::WriteSoundListToSave.

namespace Gff4 {
class BlockRef {
public:
    void GetStructListField(void* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int count);
    int pad[3];
};
}

class CClientExoApp {
public:
    void* GetSoundObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;
extern unsigned int DAT_00c34aa0;

class CSoundObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void WriteToSave(void* blockRef);
};

class CCTriggerAudioReverb {
public:
    int pad[(0x530) / 4];
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    void WriteSoundListToSave(void* blockRef);
    float unk530;
    float unk534;
    unsigned int* unk538;
    unsigned int unk53c;
};

// FUNCTION: 0x00799B90
void CCTriggerAudioVolume::WriteSoundListToSave(void* blockRef)
{
    Gff4::BlockRef list;
    int elem[3];
    unsigned int index;

    ((Gff4::BlockRef*)blockRef)->GetStructListField(&list, 0x3eef);
    if (list.pad[0] != 0) {
        list.ResizeList(unk53c);
        index = 0;
        if (unk53c > 0) {
            do {
                list.GetStructListElement(elem, index);
                unsigned int* p;
                if (index >= unk53c) {
                    p = &DAT_00c34aa0;
                } else {
                    p = unk538 + index;
                }
                CSoundObject* obj = (CSoundObject*)g_clientExoApp->GetSoundObjectById(*p);
                if (obj != 0) {
                    obj->WriteToSave(elem);
                }
                index = index + 1;
            } while (index < unk53c);
        }
    }
}
