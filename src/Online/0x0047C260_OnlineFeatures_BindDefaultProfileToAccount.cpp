// Candidate for 0x0047C260 OnlineFeatures::BindDefaultProfileToAccount. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[6];
    char buffer[4];
};
}

namespace ECBase {
class ECString {
public:

    bool EqualsNoCase(const wchar_t* s);
    std::wstring value;
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void SetInt32(unsigned int fieldId, void* value);
    ECBase::ECString GetStringById(unsigned int id, const std::wstring& defaultValue);
    void SetStringById(unsigned int id, void* value);
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
};

class File {
public:
    void GetRootRef(void* out);
};
}

class EngineServices {
public:
    static int GetBuildVersion();
};

class Stub {
public:
    int GetDword_0x0();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetAddInManager();
};

class AddInsManager {
public:
    void ApplyChanges();
};

void __cdecl __security_check_cookie(unsigned int cookie);

class OnlineFeatures {
public:
    bool BindDefaultProfileToAccount(void* name);
private:
    char pad0[0x6F10];
    Gff4::File* file6F10;
};

// FUNCTION: 0x0047C260
bool OnlineFeatures::BindDefaultProfileToAccount(void* name)
{
    if (file6F10 != 0) {
        Gff4::BlockRef root;
        file6F10->GetRootRef(&root);
        if (root.a != 0) {
            int version = 0;
            if (EngineServices::GetBuildVersion() != 0) {
                version = ((Stub*)EngineServices::GetBuildVersion())->GetDword_0x0();
            }
            root.SetInt32(0x6590, &version);
            root.SetStringById(0x6592, name);
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.a != 0) {
                unsigned int index = 0;
                if (index < list.GetListCount()) {
                    do {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.a != 0) {
                            ECBase::ECString str = elem.GetStringById(0x6594, std::wstring());
                            if (str.EqualsNoCase(L"default")) {
                                EclipseGame* game = EclipseGame::Get();
                                AddInsManager* mgr = (AddInsManager*)game->GetAddInManager();
                                mgr->ApplyChanges();
                                elem.SetStringById(0x6594, name);
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    return false;
}



