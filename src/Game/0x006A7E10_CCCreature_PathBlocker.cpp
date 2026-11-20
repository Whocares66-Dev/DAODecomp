#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace Pathfinding {
class Path {
public:
    Math::Vector4f* GetBarredPosition();
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;  // 0x14
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace SmartData {
class Attribute {
public:
    int pad0[4];
    unsigned int Get();
};
}

class CCPlaceable {
public:
    char pad0[4];
    SmartData::Attribute attr4;  // 0x4
    char pad1[0x120 - 0x14];
    Math::Vector4f position;     // 0x120
    bool Covers(Vec4* p);
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    unsigned int Size() const { return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst); }
    T& ElementAt(unsigned int n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(this->_Myfirst + n);
    }
    T& operator[](unsigned int index) {
        if (this->_Myfirst != 0) {
            if (index < Size()) {
                return ElementAt(index);
            }
        }
        return s_default;
    }
};
}

class CCArea {
public:
    int pad0[0x690 / 4];
    ECBase::ECDynArray<unsigned int> objects;  // 0x690
};

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual CCArea* GetArea();  // slot 40 (+0xA0)

    MovementPath* Movement();
    int PathBlocker();
};

// FUNCTION: 0x006A7E10
int CCCreature::PathBlocker()
{
    static const double s_blockerDistanceSquared = 25.0;
    CCPlaceable* pl;
    unsigned int result = (unsigned int)-1;
    CCArea* area = GetArea();
    if (area != 0)
    {
        MovementPath* mp = Movement();
        Math::Vector4f* bp = mp->path->GetBarredPosition();
        Vec4 pos;
        pos.x = bp->x;
        pos.y = bp->y;
        pos.z = bp->z;
        ECBase::ECDynArray<unsigned int>* objs = &area->objects;
        for (unsigned int i = 0; i < objs->size(); ++i)
            {
                pl = g_clientExoApp->GetPlaceableById((*objs)[i]);
                if (pl != 0)
                {
                    Vec4 diff;
                    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&pl->position);
                    float dsq = (diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z;
                    if (dsq <= s_blockerDistanceSquared)
                    {
                        if (pl->Covers(&pos))
                        {
                            result = pl->attr4.Get();
                            break;
                        }
                    }
                }
            }
    }
    return result;
}
