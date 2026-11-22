namespace SmartData {
class Attribute {
public:
    int Get(); int unk4, unk8, unkC;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void Set(int depth);
};

}

namespace std {
template<class A, class B> struct pair {
    __declspec(noalias) pair();
    A first;
    B second;
    __forceinline pair& operator=(const pair& rhs) {
        first = rhs.first;
        second = rhs.second;
        return *this;
    }
};
}

namespace ECBase {
template<class T> class ECList {
public:
    struct Node { Node* next; Node* prev; T value; };
    struct Position {
        const ECList* owner;
        Node* node;
        __forceinline Position& operator=(const Position& rhs) {
            owner = rhs.owner;
            node = rhs.node;
            return *this;
        }
    };
    typedef std::pair<Position, bool> Iterator;
    __declspec(noalias) T& GetFirst(Iterator& it);
    __declspec(noalias) T& GetNext_0xC(Iterator& it);
    __declspec(noalias) Iterator erase(Iterator* it);
    __declspec(noalias) bool Contains(const T& value) const;
    int unk0;
    Node* head;
    int unk8;
    T defaultValue;
};
}

void __cdecl _invalid_parameter_noinfo();

class AbilityNode {
public:
    char pad0[0x168];
    SmartData::Attribute unk168;
};

class GuiAbilityRecord {
public:
    char pad0[0x58];
    SmartData::Attribute unk58;
    char pad1[0x1b8 - 0x68];
    SmartData::Attribute unk1B8;
    char pad2[0x1f8 - 0x1c8];
    SmartData::Attribute unk1F8;
};


class AbilityTreeNode;
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray { public:
    int allocator; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return *(first + index);
    }
    __forceinline T& At(unsigned index) {
        if (index < size()) return (*this)[index];
        return s_default;
    }
};
}

class AbilityChains {
public:
    ECBase::ECDynArray<AbilityTreeNode*> children;
    GuiAbilityRecord* data;
    void AddNodeRecursive(ECBase::ECList<AbilityNode*>* list, int depth);
    AbilityNode* CreateNode(AbilityNode* parent);
};

// FUNCTION: 0x0062DB40
void AbilityChains::AddNodeRecursive(ECBase::ECList<AbilityNode*>* list, int depth)
{
    if (list != 0) {
        typedef ECBase::ECList<AbilityNode*>::Iterator Iterator;
        Iterator it;
        Iterator erased;
        int attr;
        if (data == 0) attr = 0;
        else attr = data->unk58.Get();
        list->GetFirst(it);
        while (it.second) {
            bool ok = it.second;
            ECBase::ECList<AbilityNode*>::Node* b = it.first.node;
            AbilityNode** value;
            if (ok) {
                const ECBase::ECList<AbilityNode*>* a = it.first.owner;
                if (a == 0) _invalid_parameter_noinfo();
                if (b == a->head) _invalid_parameter_noinfo();
                value = &b->value;
            } else value = &list->defaultValue;
            AbilityNode* node = *value;
            if (node == 0 || node->unk168.Get() != attr) {
                list->GetNext_0xC(it);
            } else {
                CreateNode(node);
                erased = it;
                list->GetNext_0xC(it);
                list->erase(&erased);
            }
        }
        if (data != 0) {
            data->unk1F8.Set(depth);
            if (data->unk1B8.Get() != 0xc) depth = depth + 1;
        }
        int n = children.size();
        for (int idx = 0; idx < n; ++idx)
            ((AbilityChains*)children.At(idx))->AddNodeRecursive(list, depth);
    }
}
