namespace std {
struct wstring {
    int pad[7];
};
}

class CreaturePool {
public:
    CreaturePool(const std::wstring& name);
    char pad0[0x20];
};

class CreaturePoolRef {
public:
    CreaturePool* pool;
    void Ensure(const std::wstring& name);
};

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const std::wstring& name)
{
    if (pool == 0) {
        pool = new CreaturePool(name);
    }
}
