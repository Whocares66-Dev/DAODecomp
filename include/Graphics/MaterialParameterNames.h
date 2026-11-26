#pragma once

namespace ECBase { class ECString; }

namespace Graphics {

// The process-wide name <-> id table of material parameters (a singleton). Only the members its users call are
// declared here: Get 0x00506CD0, GetOrAddId 0x00506D40, GetName 0x00506870. Its fields (a string map plus an
// id -> name hash map, guarded by s_mutex) are not declared yet: the defining units (0x005067A0..0x00506D40) still
// carry their own layouts.
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);   // an ECString*
    unsigned int GetOrAddId(const ECBase::ECString& name);  // 0x00506D40
    unsigned int FindId(void* name);       // 0x005067A0: the id of a name already registered
    void* GetName(unsigned int id);        // the name, an ECString*
};

}
