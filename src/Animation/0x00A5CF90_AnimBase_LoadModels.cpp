namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char buf[28];
};
}

class AnimModelLods {
public:
    bool LoadModels(void* modelNames, void* a, unsigned int b, int c, int d, int async, void* readyModel);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool SetPosition(void* position);
    bool SetOrientation(void* orientation);
    void FormatModelKey(unsigned int value, void* dest);
    bool LoadModels(void* a, unsigned int b, int name, int c, void* d, void* e, int f, void* g);
};

// FUNCTION: 0x00A5CF90
bool AnimBase::LoadModels(void* a, unsigned int b, int name, int c, void* d, void* e, int f, void* g)
{
    std::wstring key;
    FormatModelKey(b, &key);
    bool ok = modelLods->LoadModels(a, &key, b, name, c, f, g);
    if (ok) {
        SetPosition(d);
        SetOrientation(e);
    }
    return ok;
}
