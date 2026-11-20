#include <xmmintrin.h>

struct TreeIter {
    int ptr;
    int extra;
};

namespace std {
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

class CDataArrays {
public:
    void* GetVector(unsigned int index);
    int GetFlag(unsigned int index);
};

namespace ECBase {
template<class T> class ECList {
public:
    T* GetPrev(std::pair<TreeIter, bool>* out);
};
}

template<class T> class ECStack : public ECBase::ECList<T> {
public:
    T* Top(std::pair<TreeIter, bool>* out);
    int pad[2];
};

class CCObject {
public:
    int GetCurrentCommand();
};

struct CmdNode {
    char pad0[2];
    unsigned char type;   // +2
    char pad1[1];
    CDataArrays* data;    // +4
};

class CCCreature : public CCObject {
public:
    char pad0[0x2cc];
    ECStack<int> stack;   // 0x2cc
    int stackCount;       // 0x2d4
    bool GetMoveToLocationTarget(float* targetOut);
};

// FUNCTION: 0x006AD9A0
bool CCCreature::GetMoveToLocationTarget(float* targetOut)
{
    ECStack<int>* st = &stack;
    CmdNode* cmd;
    if (stackCount != 0)
    {
        std::pair<TreeIter, bool> pr;
        CmdNode* v = (CmdNode*)*st->Top(&pr);
        if (pr.second)
        {
            do
            {
                if (v != 0 && v->type == 0x14)
                {
                    cmd = v;
                    goto found;
                }
                v = (CmdNode*)*st->GetPrev(&pr);
            } while (pr.second);
        }
    }
    {
        CmdNode* cur = (CmdNode*)GetCurrentCommand();
        if (cur == 0 || cur->type != 0x14)
        {
            return false;
        }
        cmd = cur;
    }
found:
    *(__m128*)targetOut = *(__m128*)cmd->data->GetVector(0);
    if (cmd->data->GetFlag(6) == 1)
    {
        return true;
    }
    return false;
}
