extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& Checked(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first+n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < Count()) return Checked(i);
        return s_default;
    }
};
}

class CCParty {
public:
    char pad0[0x234];
    ECBase::ECDynArray<unsigned int> activePartyIds;
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CCCreature;

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    static void VisitCreatures_NoOp();
};

// FUNCTION: 0x0073D710
void CCArea::VisitCreatures_NoOp()
{
    CCPlayer* player = g_clientExoApp->player;
    if (player == 0)
        return;
    CCParty* party = player->party;
    if (party == 0)
        return;
    ECBase::ECDynArray<unsigned int>* v = &party->activePartyIds;
    unsigned int i = 0;
    while (i < (unsigned int)v->size()) {
        g_clientExoApp->GetCreatureById((*v)[i]);
        ++i;
    }
}
