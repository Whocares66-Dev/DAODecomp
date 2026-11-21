// Candidate for 0x0047BDF0 OnlineFeatures::RemoveCurrentAccountProfile. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned int size;
    unsigned int res;
    char extra[4];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:

    bool operator==(const ECString& other);
    void Assign(const wchar_t* s);
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    BlockRef* GetStructListElement(BlockRef* out, unsigned int index);
    void RemoveListElement(unsigned int index);
    ECBase::ECString GetStringById(unsigned int id, const std::wstring& defaultValue);
};
class File {
public:
    void GetRootRef(BlockRef* out);
};
}

class OnlineFeatures {
public:
    bool RemoveCurrentAccountProfile();
private:
    char pad0[0x6C58];
    ECBase::ECString unk6C58;
    char pad1[0x6F10 - 0x6C58 - sizeof(ECBase::ECString)];
    Gff4::File* file6F10;
};

// FUNCTION: 0x0047BDF0
bool OnlineFeatures::RemoveCurrentAccountProfile()
{
    if (file6F10 != 0) {
        Gff4::BlockRef root;
        file6F10->GetRootRef(&root);
        if (root.a != 0) {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.a != 0) {
                unsigned int index = 0;
                if (index < list.GetListCount()) {
                    do {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.a != 0) {
                            ECBase::ECString value = elem.GetStringById(0x6594, std::wstring());
                            if (value == unk6C58) {
                                list.RemoveListElement(index);
                                unk6C58.Assign(L"");
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    unk6C58.Assign(L"");
    return false;
}


