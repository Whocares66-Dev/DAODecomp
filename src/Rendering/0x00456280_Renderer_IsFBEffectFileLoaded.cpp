// Candidate for 0x00456280 Renderer::IsFBEffectFileLoaded.

namespace ECBase {
class ECString {
public:
    int unk0[7];
    bool EqualsNoCase(ECString* other);
};
template<class T> class ECDynArray {
public:
    T* begin;
    T* end;
    static T s_default;
};
}

extern ECBase::ECDynArray<ECBase::ECString> DAT_00C1EB0C;

class Renderer {
public:
    static bool IsFBEffectFileLoaded(ECBase::ECString* name);
};

// FUNCTION: 0x00456280
bool Renderer::IsFBEffectFileLoaded(ECBase::ECString* name)
{
    unsigned i = 0;
    bool found = false;
    int count = DAT_00C1EB0C.begin == 0 ? 0 : (DAT_00C1EB0C.end - DAT_00C1EB0C.begin);
    while (!found) {
        ECBase::ECString* begin = DAT_00C1EB0C.begin;
        ECBase::ECString* end = DAT_00C1EB0C.end;
        if (i >= (unsigned)count) break;
        ECBase::ECString* other;
        if (begin == 0 || i >= (unsigned)(end - begin))
            other = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        else
            other = begin + i;
        if (name->EqualsNoCase(other))
            found = true;
        ++i;
    }
    return found;
}
