struct HNode { char pad[16]; unsigned hash; };
struct GASValue {
    unsigned char type, flags;
    short unk2; int unk4, unk8, unkC;
    void FUN_00983480(const GASValue*) throw();
    void FUN_00983360() throw();
    GASValue() throw() : type(0), flags(0) {}

};
struct Entry { int key; GASValue value; int extra; };
struct HashData { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct HashSet { HashData* data; unsigned FindIndex(HNode* const* key, unsigned index) throw(); };
class GASEnvironment;
class GASObjectInterface {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual bool f11(GASEnvironment*, HNode* const*, bool) throw();
};
class GASObject {
public:
    virtual void f0();
    GASObject* parent;
    HashSet members;
    char padC[4];
    GASObjectInterface interfaceObject;
    bool FUN_0099C840(GASEnvironment*, HNode* const*, bool) throw();
};
// Finds a member or delegates the lookup to the parent object.
// FUNCTION: 0x0099C840
bool GASObject::FUN_0099C840(GASEnvironment* env, HNode* const* name, bool searchParent) {
    GASValue value;
    HashData* data = members.data;
    if (data) {
        int index = members.FindIndex(name, (*name)->hash & data->mask);
        if (index >= 0) {
            Entry* entry = &data->entries[index];
            if (entry) {
                GASValue* found = &entry->value;
                value.FUN_00983480(found);
                value.flags = found->flags;
                if (value.type >= 5) value.FUN_00983360();
                return true;
            }
        }
    }
    if (searchParent) {
      GASObject* p = parent;
      if (p) {
        bool result = p->interfaceObject.f11(env, name, true);
        if (value.type >= 5) value.FUN_00983360();
        return result;
      }
    }
    return false;
}




