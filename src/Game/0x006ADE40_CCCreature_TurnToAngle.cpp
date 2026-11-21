// Candidate for 0x006ADE40 CCCreature::TurnToAngle.
#include <dao_x87.h>

struct Iterator { int a, b; };
namespace std {
template<class A, class B> struct pair { pair(); A first; B second; };
}

namespace Math {
struct __declspec(align(16)) Vector4f { float x, y, z, w; };
}

class CDataArrays {
public:
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class Stub {
public:
    void* ListFrontOrDefault(void* pair);
};

namespace ECBase {
class ECList {
public:
    void* GetNext_0xC(void* it);
};
}

class CCCreature {
public:
    int pad0[0x2dc / 4];
    void* ptr2dc;
    void TurnToAngle(float angle);
    int QueueTurnCommand(float angle);
};

// FUNCTION: 0x006ADE40
void CCCreature::TurnToAngle(float angle)
{

    float rad = (float)(-angle * 0.017453279346227646);
    float s, c;
    DAO_SinCos(rad, &s, &c);
    Math::Vector4f v;
    v.x = s;
    v.y = c;
    v.z = 0.0f;

    char* obj = (char*)ptr2dc;
    char* node = *(char**)obj;
    if (node != 0 && node[2] == 0x29)
    {
        Stub* list = (Stub*)(obj + 0xc);
        std::pair<Iterator, unsigned char> pr;
        void* it = list->ListFrontOrDefault(&pr);
        node = *(char**)it;
        while (pr.second == 1)
        {
            if (node != 0 && *(int*)node == 0x28)
            {
                CDataArrays* d = *(CDataArrays**)(node + 0x1c);
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = ((ECBase::ECList*)list)->GetNext_0xC(&pr);
            node = *(char**)it;
        }
    }
    else
    {
        std::pair<Iterator, unsigned char> pr;
        void* it = ((Stub*)((char*)this + 0x2cc))->ListFrontOrDefault(&pr);
        node = *(char**)it;
        while (pr.second)
        {
            if (node != 0 && node[2] == 0x29)
            {
                CDataArrays* d = *(CDataArrays**)(node + 4);
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = ((ECBase::ECList*)((char*)this + 0x2cc))->GetNext_0xC(&pr);
            node = *(char**)it;
        }
    }
    QueueTurnCommand(angle);
}




