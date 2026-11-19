namespace std {
struct wstring {
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int pad[6];
    void Assign(const wchar_t* s);
};
}

class Resource {
public:
    int UpdateLoadState();
    void* GetBuffer();
};

class Resources {
public:
    Resource* resource;
    bool LockSource();
    bool UnlockSource();
    void* Data();
};

// FUNCTION: 0x004D56D0
void* Resources::Data()
{
    void* result = 0;
    if (LockSource())
    {
        result = resource->GetBuffer();
        UnlockSource();
        if (result != 0)
            return result;
    }
    std::wstring name;
    int state = resource->UpdateLoadState();
    ECBase::ECString* str = (ECBase::ECString*)&name;
    switch (state)
    {
    case 0:
        str->Assign(L"Not Loaded");
        break;
    case 1:
        str->Assign(L"Loading");
        break;
    case 2:
        str->Assign(L"Loaded");
        break;
    case 3:
        str->Assign(L"Error On Load");
        break;
    }
    return result;
}
