#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
void __cdecl operator_delete(void* p);
void* operator_new(unsigned int size);
char* strtok_s(char* str, const char* delim, char** ctx);
int atoi(const char* s);

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count = 0);
    void resize(unsigned int n);
    ~vector();
    int pad[4];
};
}

namespace Physics {
class ActorUserRecord;
class ShapeUserRecord;

class PhysicsScene {
public:
    char pad0[0x190];
    int unk190;
    int unk194;
    int unk198;
    void RecordLoadedActor(NxActor* actor);
};

class NXU_userNotify {
public:
    virtual ~NXU_userNotify();
};

class UserDataEncoder : public NXU_userNotify {
public:
    int unk4;
    int unk8;
    std::vector<ActorUserRecord> actors;
    std::vector<ShapeUserRecord> shapes;
    std::vector<unsigned int> indices;
    char* unk3C;
    int unk40;
    PhysicsScene* scene44;
    virtual ~UserDataEncoder();
    void NXU_notifyActor(NxActor* param_1, char* param_2);
};
}

// FUNCTION: 0x0082A6F0
void Physics::UserDataEncoder::NXU_notifyActor(NxActor* param_1, char* param_2)
{
    if (scene44 != 0) {
        int len = strlen(param_2);
        if (unk40 < len) {
            operator_delete(unk3C);
            unk3C = (char*)operator_new(len + 1);
            unk40 = len;
        }
        char* dst = unk3C;
        char* src = param_2;
        char c2;
        do {
            c2 = *src;
            *dst = c2;
            src++;
            dst++;
        } while (c2 != 0);
        scene44->RecordLoadedActor(param_1);
        char* ctx = 0;
        char* tok = strtok_s(unk3C, ",", &ctx);
        int id = atoi(tok);
        int base = scene44->unk198;
        if (id != -1) {
            param_1->userData = (void*)(unk4 * 0x10 + scene44->unk190);
            unk4++;
        }
        NxActor* t = param_1;
        unsigned int count = t->getNbShapes();
        NxShape*const* arr = t->getShapes();
        unsigned int i = 0;
        if (count > 0) {
            do {
                char* tok2 = strtok_s(0, ",", &ctx);
                int v = atoi(tok2);
                if (v != -1) {
                    arr[i]->userData = (void*)(base + unk8 * 12);
                    unk8++;
                    arr[i]->setGroup(5);
                }
                i++;
            } while (i < count);
        }
    }
}



