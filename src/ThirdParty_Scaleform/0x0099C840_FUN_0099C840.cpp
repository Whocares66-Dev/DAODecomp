#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct HNode { char pad[16]; unsigned hash; };
void __fastcall FUN_00983480(GASValue*, void*, const GASValue*);
struct Entry { int key; GASValue value; int extra; };
struct HashData { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct HashSet { HashData* data; unsigned FindIndex(HNode* const* key, unsigned index) throw(); };
class GASObject {
public:
    virtual void f0();
    GASObject* parent;
    HashSet members;
    char padC[4];
    char interfaceObject[4];
    bool FUN_0099C840(GASEnvironment*, HNode* const*, bool) throw();
};
// Finds a member or delegates the lookup to the parent object.
// FUNCTION: 0x0099C840
bool GASObject::FUN_0099C840(GASEnvironment* env, HNode* const* name, bool searchParent) {
    GASValue value;
    value.type = 0;
    reinterpret_cast<unsigned char*>(&value)[1] = 0;
    HashData* data = members.data;
    if (data) {
        int index = members.FindIndex(name, (*name)->hash & data->mask);
        if (index >= 0) {
            Entry* entry = &data->entries[index];
            if (entry) {
                GASValue* found = &entry->value;
                ((void (__thiscall*)(GASValue*, const GASValue*))FUN_00983480)(&value, found);
                reinterpret_cast<unsigned char*>(&value)[1] = reinterpret_cast<unsigned char*>(found)[1];
                if (value.type >= 5) value.FUN_00983360();
                return true;
            }
        }
    }
    if (searchParent) {
      GASObject* p = parent;
      if (p) {
        // vf11 has a placeholder signature in the verified interface.
        typedef bool (__thiscall *HasMember)(GASObjectInterface*, GASEnvironment*, HNode* const*, bool);
        GASObjectInterface* receiver = reinterpret_cast<GASObjectInterface*>(p->interfaceObject);
        bool result = (*reinterpret_cast<HasMember**>(receiver))[11](receiver, env, name, true);
        if (value.type >= 5) value.FUN_00983360();
        return result;
      }
    }
    return false;
}




