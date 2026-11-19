// Candidate for 0x0070F2F0 GameModeExplore::GetHostileTargetOfCreature.

namespace std {
struct TreeIteratorStandIn {
    int unk0[2];
};
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

class CDataArrays {
public:
    int GetObject(unsigned int index);
};

class CCommand {
public:
    char pad0[2];
    unsigned char type;   // +0x02
    unsigned char unk3;
    CDataArrays* data;    // +0x04
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    bool GetByte_0xC();
};

namespace ECBase {
template<class T> class ECList {
public:
    void* GetPrev(void* cursor);
};
}

template<class T> class ECStack : public ECBase::ECList<T> {
public:
    int pad0[2];
    T* Top(std::pair<std::TreeIteratorStandIn, bool>* it);
};

class CCObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75();
    virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83();
    virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87();
    virtual void vf88(); virtual void vf89(); virtual void vf90(); virtual void vf91();
    virtual void vf92(); virtual void vf93(); virtual void vf94(); virtual void vf95();
    virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void vf112(); virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual int vf116();
    int pad4[(0x2cc - 4) / 4];
    ECStack<int> list2CC;      // +0x2cc
    int unk2D4;                // +0x2d4
    int GetCurrentCommand();
};

class GameModeExplore {
public:
    static int __stdcall GetHostileTargetOfCreature(void* creature);
};

// FUNCTION: 0x0070F2F0
int __stdcall GameModeExplore::GetHostileTargetOfCreature(void* creature)
{
    CCObject* obj = (CCObject*)creature;
    unsigned int id = 0xffffffff;
    if (obj->vf116() != 0) {
        return -1;
    }
    ECStack<int>* list = &obj->list2CC;
    if (obj->unk2D4 != 0) {
        std::pair<std::TreeIteratorStandIn, bool> it;
        int* p = list->Top(&it);
        CCommand* cmd = (CCommand*)*p;
        if (it.second) {
            do {
                if (cmd != 0 && (cmd->type == 1 || cmd->type == 0x19)) {
                    CDataArrays* arr = cmd->data;
                    unsigned int objId = arr->GetObject(0);
                    int c = g_clientExoApp->GetCreatureById(objId);
                    if (c != 0) {
                        if (((Stub*)(c + 0x4e8))->GetByte_0xC()) {
                            id = objId;
                            if (objId != 0xffffffff) {
                                goto done;
                            }
                            break;
                        }
                    }
                }
                p = (int*)list->GetPrev(&it);
                cmd = (CCommand*)*p;
            } while (it.second);
        }
    }
    CCommand* cmd2 = (CCommand*)obj->GetCurrentCommand();
    if (cmd2 != 0 && (cmd2->type == 1 || cmd2->type == 0x19)) {
        CDataArrays* arr2 = cmd2->data;
        unsigned int id2 = arr2->GetObject(0);
        int c2 = g_clientExoApp->GetCreatureById(id2);
        if (c2 != 0 && ((Stub*)(c2 + 0x4e8))->GetByte_0xC()) {
            id = id2;
        }
    }
done:
    return id;
}
