namespace std {
template<class T> struct _Tree_iterator {
    int pad[2];
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair();
};
}

namespace ECBase {
template<class T> class ECList {
public:
    int* GetNext_0xC(void* iterator);
    int* ListFrontOrDefault(void* iterator);
};
}

class CCObject {
public:
    int pad0[0xB3];
    ECBase::ECList<int> commandQueue;
    int GetCommandByIndex(unsigned short param_1);
};

// FUNCTION: 0x0073C6D0
int CCObject::GetCommandByIndex(unsigned short param_1)
{
    std::pair<std::_Tree_iterator<int>, bool> it;
    int* piVar1 = commandQueue.ListFrontOrDefault(&it);
    int iVar2 = *piVar1;
    unsigned int uVar3 = 0;
    if (iVar2 != 0) {
        do {
            if (uVar3 == param_1) {
                return iVar2;
            }
            piVar1 = commandQueue.GetNext_0xC(&it);
            iVar2 = *piVar1;
            uVar3 = uVar3 + 1;
        } while (iVar2 != 0);
    }
    return 0;
}
