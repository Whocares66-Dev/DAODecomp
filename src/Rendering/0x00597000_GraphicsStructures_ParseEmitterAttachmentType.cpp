// Candidate for 0x00597000 GraphicsStructures::ParseEmitterAttachmentType.

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    int pad[7];
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static int __stdcall ParseEmitterAttachmentType(void* name);
};
}

// FUNCTION: 0x00597000
int __stdcall GraphicsStructures::GraphicsStructures::ParseEmitterAttachmentType(void* name)
{
    bool bVar1;
    {
        std::wstring s("AllShapes");
        bVar1 = ((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)&s);
    }
    if (bVar1) {
        return 1;
    }
    {
        std::wstring s("Node");
        bVar1 = ((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)&s);
    }
    if (bVar1) {
        return 2;
    }
    {
        std::wstring s("Shape");
        bVar1 = ((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)&s);
    }
    if (bVar1) {
        return 3;
    }
    {
        std::wstring s("ParentCrust");
        bVar1 = ((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)&s);
    }
    return bVar1 ? 4 : 1;
}
