// Candidate for 0x0079A000 CCTriggerAudioVolume::ReadSoundList.

class CResGFF {
public:
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    unsigned int GetStructType(unsigned int* structHandle);
    unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
};

class GffList {
public:
    char pad[0x14];

};

extern unsigned int DAT_00c34aa0;
template<class T> class FixedArray {
public:
    void Resize(unsigned int count);
    T* data; unsigned int count;
    __forceinline T& operator[](unsigned int i) { if (i >= count) return DAT_00c34aa0; return data[i]; }
};

namespace Math { struct Vector4f { float x,y,z,w; }; }
#include "CGameObject.h"
class CCObject : public CGameObject {
public:
    int pad18[(0x120-0x18)/4];
    Math::Vector4f position;
    int pad130[(0x440-0x130)/4];
    void SetPosition(const Math::Vector4f* position, bool force);
};

void* operator new(unsigned int size);

class CCSoundObject : public CCObject {
public:
    virtual ~CCSoundObject();
    int pad440[(0x4e0-0x440)/4];
    int LoadFromAreaStruct(void* gff, void* gffStruct);
};

class CCSoundObjectPannable : public CCSoundObject {
public:
    CCSoundObjectPannable(void* owner, int objectId);

};

class CCTriggerAudioReverb : public CCObject {
public:
    int pad440[(0x530-0x440) / 4];
};

extern unsigned int DAT_00c34aa0;

inline void* operator new(unsigned int, void* p) { return p; }

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    int ReadSoundList(CResGFF* gff, unsigned int* gffStruct);
    float unk530;
    float unk534;
    FixedArray<unsigned int> unk538;
};

// FUNCTION: 0x0079A000
int CCTriggerAudioVolume::ReadSoundList(CResGFF* gff, unsigned int* gffStruct)
{
    unsigned int count;
    unsigned int i;
    unsigned int elem;
    int success;
    GffList list;
    if (gff->GetList(&list, (unsigned int*)gffStruct, "SoundList") != 0) {
        count = gff->GetListCount(&list);
        unk538.Resize(count);
        i = 0;
        if (i < count) {
            do {
                if (gff->GetListElement(&elem, &list, i) != 0 && gff->GetStructType(&elem) == 6) {
                    unsigned int id = gff->ReadFieldDWORD(&elem, "ObjectId", &success, 0xffffffff);
                    CCSoundObject* so;
                    so = new CCSoundObjectPannable(this, id);
                    if (so != 0) {
                        if (so->LoadFromAreaStruct(gff, &elem)) {
                            so->SetPosition(&position, false);
                            unsigned int v = so->CGameObject_data.Get();
                            unk538[i] = v;
                        } else {
                            delete so;
                        }
                    }
                }
                i = i + 1;
            } while (i < count);
        }
    }
    return 1;
}

