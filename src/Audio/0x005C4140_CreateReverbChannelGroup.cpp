// Candidate for 0x005C4140 CreateReverbChannelGroup.
#include <windows.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p) throw();

namespace std {
struct string {
    int alloc;
    char raw[16];
    unsigned size;
    unsigned capacity;
    ~string() {
        if (capacity >= 0x10) {
            operator_delete(*(void**)raw);
        }
    }
    const char* c_str() const {
        return capacity >= 0x10 ? *(const char**)raw : (const char*)raw;
    }
};
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace EclipsePrivate {
class ReverbChannelGroup {
public:
    ReverbChannelGroup();
    ~ReverbChannelGroup();
    static void* operator new(unsigned int n) { return operator_new(n); }
    static void operator delete(void* p) { operator_delete(p); }
    bool CreateGroupAndDSP(const char* s, int index, ReverbChannelGroup* parent, bool flag);
    char pad[0x1a4];
};

}
namespace std {
struct wstring {
    string FUN_004C3AE0();
};
}

namespace EclipsePrivate {
    extern std::vector<ReverbChannelGroup*> g_reverbChannelGroups;
}

using EclipsePrivate::ReverbChannelGroup;

// FUNCTION: 0x005C4140
ReverbChannelGroup* __cdecl CreateReverbChannelGroup(std::wstring* name, int index, ReverbChannelGroup* parent, bool withDsp)
{
    ReverbChannelGroup* group = new ReverbChannelGroup();
    {
        ReverbChannelGroup* entry = group;
        std::string s = name->FUN_004C3AE0();
        if (group->CreateGroupAndDSP(s.c_str(), index, parent, 0)) {
            EclipsePrivate::g_reverbChannelGroups.push_back(entry);
            return group;
        }
        delete group;
        return 0;
    }
}

