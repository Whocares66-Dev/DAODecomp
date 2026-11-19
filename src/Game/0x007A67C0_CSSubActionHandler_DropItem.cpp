// Candidate for 0x007A67C0 CSSubActionHandler::DropItem.
#include <xmmintrin.h>

typedef void *(__thiscall *VFn)(void *);
typedef int (__thiscall *IFn)(void *);
typedef int (__thiscall *ItemFn)(void *self, void *area, void *pos, unsigned int zero);

struct Vector3 {
    float x, y, z;
};

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
    Vec4() {
        x = 0.0;
        y = 0.0;
        z = 0.0;
    }
};

class CDataArrays {
public:
    int GetObject(unsigned int index);
    Vector3 *GetVector(unsigned int index);
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CClientExoApp {
public:
    void *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCArea;

class CCObject {
public:
    CCArea *Area();
    static void __cdecl AddPlayAnimationSubAction(void *owner, int a, int b, int c, int d, int e, int f);
};

class ItemMove {
public:
    int p0, p1, p2, p3, p4, p5, p6, p7;
    ~ItemMove() throw();
};

struct RawMove {
    int p0, p1, p2, p3, p4, p5, p6, p7;
    int q0, q1, q2, q3, q4, q5, q6, q7;
    int r0, r1, r2, r3, r4, r5, r6, r7;
};

class ItemLocation {
public:
    void *RemoveItemFromItsLocation_stdcall(void *out, void *item, int count);
};

class CSSubActionHandler {
public:
    int DropItem(void *subAction, void *owner);
};

// FUNCTION: 0x007A67C0
int CSSubActionHandler::DropItem(void *subAction, void *owner)
{
    Vec4 vec;
    CDataArrays *arrays = ((SubAction *)subAction)->arrays;
    unsigned int id = arrays->GetObject(0);
    *(__m128 *)&vec = *(__m128 *)arrays->GetVector(0);
    int flag = arrays->GetFlag(0);
    void *obj = ((VFn *)*(void **)owner)[4](owner);
    if (obj != 0) {
        int r = ((IFn *)*(void **)obj)[0x74](obj);
        if (r != 1) {
            void *item = g_clientExoApp->GetItemById(id);
            if (flag == 0) {
                CCObject::AddPlayAnimationSubAction(owner, 0xffff, 1, 0, 0, -1, 0);
                arrays->SetFlag(0, 1);
                return 0;
            }
            if (item != 0) {
                RawMove raw;
                ItemMove *move = (ItemMove *)&raw;
                ItemLocation *loc = (ItemLocation *)((char *)obj + 0x440);
                char c = *(char *)loc->RemoveItemFromItsLocation_stdcall(move, item, -1);
                move->~ItemMove();
                if (c != 0) {
                    void *vt = *(void **)item;
                    ((ItemFn *)vt)[62](item, ((CCObject *)obj)->Area(), &vec, 0);
                    return 1;
                }
            }
            return -1;
        }
    }
    return -3;
}
