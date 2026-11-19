namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

class GraphicsStructures {
public:
    static int __stdcall ParseCollisionGroup(void* groupName);
};

// FUNCTION: 0x00596E40
int __stdcall GraphicsStructures::ParseCollisionGroup(void* groupName)
{
    ECBase::ECString* s = (ECBase::ECString*)groupName;
    bool b;
    {
        std::wstring t("None");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 0;
    }
    {
        std::wstring t("Particles");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 1;
    }
    {
        std::wstring t("Cloth");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 2;
    }
    {
        std::wstring t("Creatures");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 3;
    }
    {
        std::wstring t("Controllers");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    return b ? 4 : 0;
}
