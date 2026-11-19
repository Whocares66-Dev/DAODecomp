// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ, whole function matches. Only reference problem: the compiler-generated ~vector<CGameEffect*> (??1 std::vector) differs by 5 bytes from the library's 0x46C760 (named _Tidy); our stand-in's ~vector is a separate body. Tried writing explicit effects._Tidy() with an empty ~vector: 21 bytes, worse. Body is: reinterpret_cast<ECBase::ECDynArray<int>*>(&effects)->DeleteAllVirtual(0); with stand-in vector ~vector(){_Tidy();} (void _Tidy() throw()). Suspect the library name for 0x46C760 is ~vector (the packet says _Tidy); the 0x46C760 body may be ~vector folded with _Tidy. NAME: 0x0046C760 _Tidy may be wrong, evidence: the compiler-generated destructor call targets it (reference listed as unnamed vector<>::~vector).
namespace ECBase {
template <class T>
struct ECDynArray {
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CGameEffect;

class EffectList {
public:
    ~EffectList();

    CGameEffect* topAnimationEffect;
    std::vector<CGameEffect*> effects;
};

// FUNCTION: 0x00A648A0
EffectList::~EffectList() {
    reinterpret_cast<ECBase::ECDynArray<int>*>(&effects)->DeleteAllVirtual(0);
}
