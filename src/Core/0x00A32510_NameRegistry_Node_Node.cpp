namespace std {
class wstring {
public:
    wchar_t* ptr;
    unsigned int size;
    unsigned int cap;
    union {
        wchar_t buf[8];
    };
    ~wstring();
};
}

class Resources {
public:
    void Release();
};

namespace ECMemory {
void operator_delete(void* p);
}

namespace NameRegistry {
class Node {
public:
    std::wstring name;   // +0x00 .. +0x1c
    Resources* res;      // +0x1c
    int pad1[7];
    ~Node();
};
}

// FUNCTION: 0x00A32510
NameRegistry::Node::~Node()
{
    Resources* r = res;
    if (r != 0)
    {
        r->Release();
        ECMemory::operator_delete(r);
    }
}
