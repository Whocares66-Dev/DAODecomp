// Candidate for 0x0079A620 CCTriggerAudioVolume::LoadSoundListFromSave.

namespace Gff4 {
class BlockRef {
public:
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
    int GetRawDword(unsigned int id, unsigned int* out);

    int pad[3];
};
}

template<class T>
class FixedArray {
public:
    void Resize(unsigned int count);
    T* data; unsigned int size;
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCObject {
public:
    void SetPosition(void* position, bool force);
};

class CCSoundObject {
public:
    virtual ~CCSoundObject();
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
    int LoadFromSaveStruct(void* saveStruct);
};

class CCSoundObjectPannable : public CCSoundObject {
public:
    CCSoundObjectPannable(void* owner, int objectId);
    char pad[0x4dc];
};

__forceinline void* operator new(unsigned int size, void* where) { return where; }

void* operator new(unsigned int size);
void operator delete(void* p);

extern unsigned int DAT_00c34aa0;

class CCTriggerAudioReverb {
public:
    int pad[(0x530) / 4];
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    int LoadSoundListFromSave(void* blockRef);
    float unk530;
    float unk534;
    unsigned int* unk538;
    unsigned int unk53c;
};

// FUNCTION: 0x0079A620
int CCTriggerAudioVolume::LoadSoundListFromSave(void* blockRef)
{
    Gff4::BlockRef list;
    int elem[3];

    if (*(int*)blockRef != 0) {
        ((Gff4::BlockRef*)blockRef)->GetStructListField(&list, 0x3eef);
        unsigned int count = list.GetListCount();
        FixedArray<unsigned int>* sounds = (FixedArray<unsigned int>*)&unk538;
        sounds->Resize(count);
        unsigned int index = 0;
        if (index < count) {
            blockRef = (void*)0xffffffff;
            do {
                list.GetStructListElement(elem, index);
                int objId = ((Gff4::BlockRef*)elem)->GetRawDword(0x17, (unsigned int*)&blockRef);
                CCSoundObject* obj = new CCSoundObjectPannable(this, objId);
                if (obj != 0) {
                    if (obj->LoadFromSaveStruct(elem) != 0) {
                        ((CCObject*)obj)->SetPosition((void*)((char*)this + 0x120), false);
                        unsigned int uVar2 = ((SmartData::Attribute*)((char*)obj + 4))->Get();
                        unsigned int* dest;
                        if (index >= sounds->size) dest = &DAT_00c34aa0;
                        else dest = sounds->data + index;
                        *dest = uVar2;
                    } else {
                        delete obj;
                    }
                }
                index = index + 1;
            } while (index < count);
        }
        return 1;
    }
    return 0;
}


