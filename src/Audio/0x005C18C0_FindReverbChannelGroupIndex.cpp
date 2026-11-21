namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& source);
    ~wstring();
};
}

namespace ECBase {
struct ECString : std::wstring {
    bool operator==(void* other);
};
}

class ReverbChannelGroup {
public:
    ECBase::ECString GetName();
};

namespace EclipsePrivate {
struct ReverbChannelGroupVector {
    ReverbChannelGroup** _First;
    ReverbChannelGroup** _Last;
};
extern ReverbChannelGroupVector s_reverbChannelGroups;
extern ReverbChannelGroup* g_nullReverbChannelGroup;
}

// FUNCTION: 0x005C18C0
bool __cdecl FindReverbChannelGroupIndex(void* name, unsigned int* index) {
    ReverbChannelGroup** first = EclipsePrivate::s_reverbChannelGroups._First;
    int count = first == 0 ? 0 : (int)(EclipsePrivate::s_reverbChannelGroups._Last - first);
    unsigned int i = 0;
    while (i < (unsigned int)count) {
        ReverbChannelGroup** p;
        if (EclipsePrivate::s_reverbChannelGroups._First == 0 || i >= (unsigned int)(EclipsePrivate::s_reverbChannelGroups._Last - EclipsePrivate::s_reverbChannelGroups._First)) {
            p = &EclipsePrivate::g_nullReverbChannelGroup;
        } else {
            p = EclipsePrivate::s_reverbChannelGroups._First + i;
        }
        if ((*p)->GetName().operator==(name)) {
            *index = i;
            return true;
        }
        ++i;
    }
    return false;
}
