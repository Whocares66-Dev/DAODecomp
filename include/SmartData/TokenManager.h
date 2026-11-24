#pragma once
// SmartData::TokenManager, the smart-data tree's root registry, from the exe:
// - 0xA8 bytes (TokenManager::Get 0x00455BF0 pushes 0xA8 before operator new, then the constructor 0x005C7470);
// - vftable 0x00AFFD44, one slot: GetName 0x005C7440 (`mov eax, offset s_name; ret`);
// - +0x04 the named member table, an Attribute<ECHashMap<unsigned, IAttribute*>, NamedMemberLookup> (its constructor
//   0x005C5C20 at 0x005C74CE; ends at +0x40);
// - +0x40 the lookups, an ECDynArray (constructor 0x0040D610 at 0x005C7504; the constructor pushes this+4 into it,
//   0x005C7526);
// - +0x50 the placeholder SmartObject (0x005C5CA0 at 0x005C7511; SetPlaceholderObject 0x005C6750 reads it).
// RegisterToken (0x00456540 out of line, ret 8): hash the name, SetObject, then name the key in the member table
// (slot 0x14, SetMemberName). Inline here: GUI::ScaleformManager's constructor 0x00517790 has the same body in place.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/SmartObject.h"

namespace SmartData {

class TokenManager {
public:
    TokenManager();
    virtual const ECBase::ECString* GetName();
    static TokenManager* Get();
    // 0x005C6650, ret 8
    void SetObject(unsigned int hash, SmartObject* object);
    void RegisterToken(const ECBase::ECString& name, SmartObject* object) {
        unsigned int hash = Crc32Wide(name.c_str(), name.size());
        SetObject(hash, object);
        tokens.SetMemberName((void*)&name, hash);
    }
    static ECBase::ECString s_name;

    Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
              InternalStorage, ObserverNotification> tokens;  // +0x04
    ECBase::ECDynArray<IAttribute*> lookups;                  // +0x40
    SmartObject placeholder;                                   // +0x50
};

}
