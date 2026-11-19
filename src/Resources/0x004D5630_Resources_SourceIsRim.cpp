namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ResourceIndex {
public:
    bool FUN_004C0F10(std::wstring* name, int mode);
};

class ResourceWrapper {
public:
    int unk0;
    ResourceIndex index;
};

class Resource {
public:
    int pad0[7];
    ResourceWrapper* wrapper;
    int UpdateLoadState();
};

class Resources {
public:
    Resource* resource;
    bool SourceIsRim();
};

// FUNCTION: 0x004D5630
bool Resources::SourceIsRim()
{
    if (resource != 0)
    {
        ResourceWrapper* w = resource->wrapper;
        if (w != 0)
        {
            std::wstring name(L".rim");
            bool r = w->index.FUN_004C0F10(&name, 4);
            return r;
        }
    }
    return false;
}
