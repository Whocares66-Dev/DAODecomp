void __cdecl _invalid_parameter_noinfo();

namespace std {
    class wstring { int pad0[7]; };

    template<class A, class B> struct pair {
        A first;
        B second;
        pair(A a, B b) : first(a), second(b) {}
    };

    template<class T> struct list {
        struct _Node {
            _Node* next;
            _Node* prev;
            T value;
        };
        int unk0;
        _Node* head;
        unsigned count;
    };
}

namespace stdext {
    template<class K, class V> struct hash_map {
        int unk0;
        std::list<std::pair<const K, V> > _List;
    };
}

typedef std::list<std::pair<const std::wstring, void*> > AnimTreeList;
typedef AnimTreeList::_Node AnimTreeNode;

class CCCreature {
public:
    void ApplyAnimationTree(int kind, const std::wstring& name, char flag);
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x108 - 0x60];
    stdext::hash_map<std::wstring, void*> animationTrees;
    void ReapplyAnimationTrees();
};

typedef std::pair<AnimTreeList*, AnimTreeNode*> Iterator;

__forceinline bool different(AnimTreeNode* node, AnimTreeList* list, const Iterator& end) {
    if (!(list != 0 && list == end.first))
        _invalid_parameter_noinfo();
    return node != end.second;
}

__forceinline void reapply(CCCreatureStats* stats, AnimTreeList* list) {
    AnimTreeNode* head = (AnimTreeNode* volatile&)stats->animationTrees._List.head;
    AnimTreeNode* node = head->next;
    do {
        if (!list) {
            _invalid_parameter_noinfo();
            list = 0;
        }
        if (node == list->head)
            _invalid_parameter_noinfo();

        CCCreature* creature = (CCCreature* volatile&)stats->creature;
        creature->ApplyAnimationTree(0, node->value.first, 0);

        if (node == list->head)
            _invalid_parameter_noinfo();
        node = node->next;
    } while (different(node, list, Iterator(&stats->animationTrees._List,
                                          stats->animationTrees._List.head)));
}

// FUNCTION: 0x0071C990
void CCCreatureStats::ReapplyAnimationTrees() {
    if (animationTrees._List.count)
        reapply(this, (AnimTreeList*)((unsigned)this + 0x10c));
}
