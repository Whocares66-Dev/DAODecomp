namespace OC3Ent { namespace Face {

struct FxName {
    int* value;
    static const FxName NullName;
    FxName& operator=(const FxName& other);

    __forceinline bool Equals(const FxName& other) {
        if (value)
            return *value == *other.value;
        value = NullName.value;
        return *value == *other.value;
    }
};

void* __cdecl FxAlloc(unsigned bytes);

struct FxAnim {
    char pad0[4];
    FxName name;
    char pad8[0x4c];
};

struct FxAnimGroup {
    char pad0[4];
    FxName name;
    FxAnim* anims;
    unsigned capacity;
    unsigned count;
};

struct FxAnimGroupNode {
    FxAnimGroup group;
    FxAnimGroupNode* next;
    FxAnimGroupNode* prev;
    static void __cdecl Construct(void* node);
};

struct FxActor {
    char pad0[0x6058];
    FxAnimGroup group;
    FxAnimGroup* groups;
    unsigned capacity;
    unsigned count;
    FxAnimGroupNode* head;
};

class FxActorInstance {
public:
    char pad0[8];
    FxActor* actor;
    char padC[4];
    FxName name10;
    FxName name14;
    FxAnim* anim;
    char pad1C[4];
    double unk20;
    float unk28;
    float unk2C;
    unsigned char unk30;
    unsigned char unk31;
    int unk34;

    bool PlayAnim(const FxName& animation, const FxName& group, bool flag);
};

} }

using namespace OC3Ent::Face;

static __forceinline bool EqualNames(FxName& name, const FxName& other) {
    if (name.value)
        return *name.value == *other.value;
    name.value = FxName::NullName.value;
    return *name.value == *other.value;
}

static __forceinline FxAnimGroup* GetGroup(FxActor* actor, unsigned index) {
    unsigned count = actor->count;
    FxAnimGroup* group;
    if (index == 0) {
        group = &actor->group;
    } else if (index <= count) {
        group = &actor->groups[index - 1];
    } else {
        index -= count + 1;
        if (!actor->head) {
            actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
            FxAnimGroupNode::Construct(actor->head);
            actor->head->next = actor->head;
            actor->head->prev = actor->head;
        }
        FxAnimGroupNode* node = actor->head->next;
        for (unsigned i = index; i; --i)
            node = node->next;
        group = &node->group;
    }
    return group;
}

static __forceinline FxAnim* FindAnim(FxActor* actor, const FxName& animation, const FxName& group) {
    const unsigned arrayCount = actor->count;
    unsigned count = arrayCount;
    if (!actor->head) {
        actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->head);
        actor->head->next = actor->head;
        actor->head->prev = actor->head;
    }
    FxAnimGroupNode* node = actor->head->next;
    if (!actor->head) {
        actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->head);
        actor->head->next = actor->head;
        actor->head->prev = actor->head;
    }
    FxAnimGroupNode* end = actor->head;
    unsigned index = 0;
    if (node != end) {
        do {
            if (node->group.name.Equals(group)) {
                count = index + arrayCount + 1;
                goto found;
            }
            node = node->next;
            ++index;
        } while (node != end);
    }
    for (index = 0; index < count; ++index) {
        if (actor->groups[index].name.Equals(group)) {
            count = index + 1;
            goto found;
        }
    }
    if (EqualNames(actor->group.name, group)) {
        count = 0;
        goto found;
    }
    return 0;

found:
    index = count;
    if (index == ~0u)
        return 0;
    FxAnimGroup* g = GetGroup(actor, index);
    count = g->count;
    for (index = 0; index < count; ++index) {
        if (EqualNames(g->anims[index].name, animation)) {
            if (index != ~0u)
                return &g->anims[index];
            break;
        }
    }
    return 0;
}

// FUNCTION: 0x00A0C0A0
bool FxActorInstance::PlayAnim(const FxName& animation, const FxName& group, bool flag) {
    name10 = FxName::NullName;
    name14 = FxName::NullName;
    FxActor* a = actor;
    unk20 = -2147483648.0;
    unk28 = -2147483648.0f;
    anim = 0;
    unk30 = 0;
    unk2C = -2147483648.0f;
    unk31 = 0;
    unk34 = 2;
    anim = FindAnim(a, animation, group);
    if (anim) {
        name10 = group;
        name14 = animation;
        unk31 = flag;
        unk34 = 1;
        return true;
    }
    return false;
}
