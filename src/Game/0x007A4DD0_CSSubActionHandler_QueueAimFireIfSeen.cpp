namespace Math {
struct Vector4f { float v[4]; };
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Combat {
public:
    static bool __cdecl LineOfSightToPoint(Combat *obj, float *point, unsigned int ignoreId);
    static bool __cdecl LineOfSight(Combat *obj, int a, int b, int c);
};

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(int index, int value);
    void SetFloat(int index, float value);
    void SetFlag(int index, int value);
    void SetObject(int index, int value);
    void SetVector(unsigned int index, Math::Vector4f *value);
};

struct CCObjectSub {
    int pad0[0x19];
    int field64;
};

class CCObject {
public:
    char pad0[0xc60];
    CCObjectSub *sub;
    int AnimationLength(int id);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CSSubActionHandler {
public:
    static void __stdcall QueueAimFireIfSeen(CCObject *param_1, int param_2, float *param_3);
};

// FUNCTION: 0x007A4DD0
void __stdcall CSSubActionHandler::QueueAimFireIfSeen(CCObject *param_1, int param_2, float *param_3)
{
    if (param_1 == 0) {
        return;
    }
    bool los;
    if (param_2 != 0) {
        int attr = ((SmartData::Attribute *)(param_2 + 4))->Get();
        los = Combat::LineOfSight((Combat *)param_1, param_2, attr, 0);
    } else {
        los = Combat::LineOfSightToPoint((Combat *)param_1, param_3, 0xffffffff);
    }
    if (!los) {
        return;
    }
    CDataArrays *p = new CDataArrays();
    p->SetInteger(0, 0xf9);
    int iVar1 = param_1->sub->field64;
    if (iVar1 > 0) {
        int len = param_1->AnimationLength(0xf9);
        p->SetFloat(3, (float)len / (float)iVar1);
    }
    param_1->AddSubAction(0x25, (int)p, 0, 1, 0);

    p = new CDataArrays();
    p->SetFlag(0, 0);
    int obj;
    if (param_2 != 0) {
        obj = ((SmartData::Attribute *)(param_2 + 4))->Get();
    } else {
        obj = -1;
    }
    p->SetObject(0, obj);
    p->SetVector(0, (Math::Vector4f *)param_3);
    param_1->AddSubAction(6, (int)p, 0, 1, 0);

    p = new CDataArrays();
    p->SetInteger(0, 0xf3);
    param_1->AddSubAction(0x25, (int)p, 0, 1, 0);
}
