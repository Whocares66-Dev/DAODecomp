// Candidate for 0x0069F870 CreaturePool::CreaturePool(const std::wstring&).

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[4];
};
}

class CreaturePool {
public:
    CreaturePool(const std::wstring& name);
    std::wstring nameMember;   // +0x00
    int pad10[3];              // +0x10
    bool flag1C;               // +0x1C
};

// FUNCTION: 0x0069F870
CreaturePool::CreaturePool(const std::wstring& name)
{
    nameMember = name;
    flag1C = true;
}
