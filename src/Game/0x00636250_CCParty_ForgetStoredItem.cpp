// Candidate for 0x00636250 CCParty::ForgetStoredItem. Check: python tools/daocheck.py <this file>

void _invalid_parameter_noinfo();

struct PartyStoredItem {
    int unk0;
};

namespace std {
template <class K, class V>
struct map {
    int unk0;
    void* head;
    int pad[4];
    void* find(void* out, const K* key);
    unsigned int erase(const K* key);
};
}

class CCParty {
public:
    char pad0[0x434];
    std::map<unsigned int, PartyStoredItem> storedItems;
    void ForgetStoredItem(unsigned int itemId);
};

// FUNCTION: 0x00636250
void CCParty::ForgetStoredItem(unsigned int itemId)
{
    void* head = this->storedItems.head;
    int local[2];
    int* it = (int*)this->storedItems.find(local, &itemId);
    if (it[0] == 0 || it[0] != (int)&this->storedItems) {
        _invalid_parameter_noinfo();
    }
    if (it[1] != (int)head) {
        this->storedItems.erase(&itemId);
    }
}
