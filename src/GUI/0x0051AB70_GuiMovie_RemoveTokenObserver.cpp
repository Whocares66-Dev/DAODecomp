namespace stdext {
class hash_map {
public:
    unsigned int erase(void* key);
};
}

class StringMap {
public:
    void* FindOrDefault(void* key);
};

class TokenObserver {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8(int flag);
};

class TokenSet {
public:
    void FUN_005197F0(unsigned int* key);
};

class GuiMovie {
public:
    int pad0[0x3c / 4];
    int tokenMapRaw[(0x84 - 0x3c) / 4];
    TokenSet tokenSet;
    int pad1[(0x100 - 0x84 - 4) / 4];
    void RemoveTokenObserver(void* label);
};

// FUNCTION: 0x0051AB70
void GuiMovie::RemoveTokenObserver(void* label)
{
    StringMap* map = (StringMap*)tokenMapRaw;
    TokenObserver* obs = *(TokenObserver**)map->FindOrDefault(label);
    if (obs != 0) {
        unsigned int key = *(unsigned int*)((char*)obs + 0x9c);
        tokenSet.FUN_005197F0(&key);
        ((stdext::hash_map*)tokenMapRaw)->erase(label);
        obs->vf8(1);
    }
}
