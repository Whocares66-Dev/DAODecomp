// Candidate for 0x006ADCF0 CCCreature::SteerDrive.
#include <math.h>

class Vector3 {
public:
    float x, y, z;
    static float ToAngle(const Vector3& v);
};

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class CCParty {
public:
    void FlipFormationSide();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    void* ListFrontOrDefault(void* pair);
};

namespace ECBase {
    template<class T> class ECList {
    public:
        void* GetNext_0xC(void* iterator);
    };
}

namespace std {
    class _Tree_iterator;
    template<class A, class B> struct pair {
        A first;
        int unk4;
        B second;
        pair();
    };
}

class CDataArrays {
public:
    void SetFloat(int index, float value);
    void SetFlag(int index, unsigned int value);
};

struct SteerOwner {
    int* first;
    char pad4[8];
    Stub list;
};

class CCCreature {
public:
    char pad0[0x130];
    Vector3 pos;                  // 0x130
    char pad1[0x2dc - 0x13c];
    SteerOwner* owner;            // 0x2DC
    int QueueDriveCommand(float x, float y, float z, unsigned int playerIssued);
    void SteerDrive(float heading, float a, float b, unsigned int flag);
};

// FUNCTION: 0x006ADCF0
void CCCreature::SteerDrive(float heading, float a, float b, unsigned int flag)
{
    float d = Angle::Wrap(Vector3::ToAngle(pos), 0.0f, 360.0f) - heading;
    if (fabsf(d) > 90.0f)
    {
        g_clientExoApp->GetParty()->FlipFormationSide();
    }
    SteerOwner* p = owner;
    int* node = (int*)p->first;
    if (node != 0 && ((char*)node)[2] == '!')
    {
        Stub* list = &p->list;
        std::pair<std::_Tree_iterator*, bool> pr;
        int* cur = *(int**)list->ListFrontOrDefault(&pr);
        CDataArrays* arr;
        if (pr.second != true) return;
        for (;;)
        {
            if (cur != 0 && *cur == 0x10)
            {
                arr = (CDataArrays*)cur[7];
                if (arr != 0) break;
            }
            cur = *(int**)((ECBase::ECList<int>*)list)->GetNext_0xC(&pr);
            if (pr.second != true) return;
        }
        arr->SetFloat(0, heading);
        arr->SetFloat(1, a);
        arr->SetFloat(2, b);
        arr->SetFlag(1, flag & 0xff);
        arr->SetFlag(2, 1);
        return;
    }
    QueueDriveCommand(heading, a, b, flag);
}
