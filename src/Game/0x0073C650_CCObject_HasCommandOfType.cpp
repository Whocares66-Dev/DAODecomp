// best attempt, score 53 (0 = match), GPT-6.1 Terra (Codex): Best score 53, first difference +0x7: original sets dl to 1 across GetCurrentCommandType call; later differences include conditional return layout and false result register at +0x5a. Compared bool and unsigned char flags, comparison-derived flags, loop and return forms; comparison-derived flag improved 71 to 53, other forms remained 71 or worse. Suspect interprocedural knowledge that callee preserves dl.
namespace std {
template<class A, class B>
class pair {
public:
    pair();
    int pad[3];
};
}

namespace ECBase {
template<class T>
class ECList {
public:
    int unk[1];
    void* GetNext_0xC(void* iterator);
};
}

class Stub {
public:
    void* ListFrontOrDefault(void* it);
};

class CurrentAction {
public:
    short pad0;
    unsigned char commandType;
};

class CurrentActionQueue {
public:
    CurrentAction* current;
};

class CCObject {
public:
    int GetCurrentCommandType();
    int pad0[0xB3];
    ECBase::ECList<int> commandQueue;
    int pad1[3];
    CurrentActionQueue* currentActionQueue;
    unsigned char HasCommandOfType(int type);
};

__declspec(noinline) int CCObject::GetCurrentCommandType()
{
    CurrentAction* cur = currentActionQueue->current;
    if (cur != 0) {
        return cur->commandType;
    }
    return 0;
}

// FUNCTION: 0x0073C650
unsigned char CCObject::HasCommandOfType(int type)
{
    bool found = true;
    if (GetCurrentCommandType() != type) {
        found = false;
        std::pair<int, bool> it;
        CurrentAction* node = *(CurrentAction**)((Stub*)&commandQueue)->ListFrontOrDefault(&it);
        while (node) {
            if (node->commandType == type) { found = true; break; }
            node = *(CurrentAction**)commandQueue.GetNext_0xC(&it);
        }
    }
    return found;
}
