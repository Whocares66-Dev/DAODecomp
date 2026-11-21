extern "C" void __cdecl _invalid_parameter_noinfo();
class RIMTree;

namespace std {
template<class T>
struct vector {
    int unk0;
    RIMTree** first;
    RIMTree** last;
    RIMTree** end;
    bool empty();
    __forceinline unsigned size() {
        if (!first) return 0;
        return last - first;
    }
    __forceinline RIMTree*& checkedAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline RIMTree*& at(unsigned i);
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    static T s_default;
};
}

template<class T> __forceinline RIMTree*& std::vector<T>::at(unsigned i) {
    if (i < size()) return checkedAt(i);
    return ECBase::ECDynArray<RIMTree*>::s_default;
}

class RIMTree {
public:
    RIMTree* FindNode(void* name);
};

class RIMTreeManager {
public:
    char pad0[8];
    RIMTree* rootTree;
    char pad1[0x44];
    std::vector<RIMTree*> childTrees;
    RIMTree* FindNode(void* name);
};

// FUNCTION: 0x00A58F30
RIMTree* RIMTreeManager::FindNode(void* name) {
    RIMTree* found = rootTree->FindNode(name);
    if (!found) {
        std::vector<RIMTree*>* children = &childTrees;
        if (!children->empty()) {
            unsigned count = children->size();
            for (unsigned i = 0; i < count && !found; ++i) {
                found = children->at(i)->FindNode(name);
            }
        }
    }
    return found;
}
