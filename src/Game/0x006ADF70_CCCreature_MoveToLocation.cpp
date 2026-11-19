// Candidate for 0x006ADF70 CCCreature::MoveToLocation.

namespace Math { class Vector4f; }

class CDataArrays {
public:
    void SetFlag(int index, int value);
    void SetFloat(int index, float value);
    void SetVector(unsigned int index, Math::Vector4f* value);
    void SetInteger(int index, int value);
};

namespace std {
    template<class A, class B> struct pair {
        pair();
        int first;
        int pad;
        unsigned char second;
    };
}

class Stub {
public:
    void* ListFrontOrDefault(void* out);
};

namespace ECBase {
    class ECList {
    public:
        void* GetNext_0xC(void* it);
    };
}

class MoveObj {
public:
    char pad0[2];
    unsigned char kind;       // 0x02
    unsigned char pad3;
    CDataArrays* data;        // 0x04
    char pad8[8];
    int unk10;                // 0x10
};

class MoveHolder {
public:
    MoveObj* obj;             // 0x00
    char pad4[8];             // 0x04 - 0x0B
    // list object at 0x0C
};

class CCCreature {
public:
    char pad0[0x2DC];
    MoveHolder* holder;       // 0x2DC
    int QueueMoveToLocation(void* pos, int run, float f, int a, int b, int c, int d, int e, int g, int h, int i);
    void MoveToLocation(void* point, int run, float distance, int playerIssued, int delay);
};

// FUNCTION: 0x006ADF70
void CCCreature::MoveToLocation(void* point, int run, float distance, int playerIssued, int delay)
{
    MoveObj* obj = holder->obj;
    if (obj == 0 || obj->kind != 0x14)
    {
        QueueMoveToLocation(point, run, distance, playerIssued, delay, 0, 0, 1, -1, 0, 0);
        return;
    }
    obj->unk10 = 1;
    void* list = (char*)holder + 0xc;
    std::pair<int, bool> pr;
    void** slot = (void**)((Stub*)list)->ListFrontOrDefault(&pr);
    int* node = (int*)*slot;
    while (pr.second == 1)
    {
        if (node != 0 && node[0] == 0xe)
        {
            CDataArrays* d = (CDataArrays*)node[7];
            if (d != 0)
            {
                d->SetFlag(1, run);
                d->SetFloat(0, distance);
                d->SetVector(1, (Math::Vector4f*)point);
                d->SetFlag(3, 1);
                d->SetFlag(6, playerIssued);
                d->SetInteger(0, delay);
                break;
            }
        }
        slot = (void**)((ECBase::ECList*)list)->GetNext_0xC(&pr);
        node = (int*)*slot;
    }
    if (obj->data != 0)
    {
        obj->data->SetVector(0, (Math::Vector4f*)point);
        obj->data->SetFlag(6, playerIssued);
    }
}
