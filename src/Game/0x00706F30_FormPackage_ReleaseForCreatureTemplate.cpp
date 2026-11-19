// Candidate for 0x00706F30 FormPackage::ReleaseForCreatureTemplate.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned size;
    int pad1;
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(std::wstring* other);
};
}

class RimRefCount {
public:
    static void Release(void* slot);
};

class FormPackage {
public:
    static char s_slots[1];
};

// FUNCTION: 0x00706F30
void __cdecl ReleaseForCreatureTemplate(void* creature)
{
    std::wstring local(*(std::wstring*)((char*)creature + 0x1cc));
    if (local.size != 0) {
        unsigned i = 0;
        ECBase::ECString* p = (ECBase::ECString*)(FormPackage::s_slots + 0x1c);
        do {
            if (*((char*)p + 0x1c) != 0 && p->EqualsNoCase(&local)) {
                RimRefCount::Release(FormPackage::s_slots + i * 0x40);
                break;
            }
            ++i;
            p = (ECBase::ECString*)((char*)p + 0x40);
        } while (i < 9);
    }
}
