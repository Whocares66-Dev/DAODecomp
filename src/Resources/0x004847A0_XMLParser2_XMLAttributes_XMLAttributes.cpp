// Candidate for 0x004847A0 XMLParser2::XMLAttributes::~XMLAttributes.

void __cdecl operator_delete(void* p);

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> struct list {
    void* head;
    void* tail;
    void clear();
};
}

namespace XMLParser2 {
class XMLAttributesBase {
public:
    int pad0;
    std::list<int> lst;
    int pad0c[2];
    void* ptr14;
    int unk18;
    int unk1C;
    ~XMLAttributesBase() {
        if (ptr14 != 0) {
            operator_delete(ptr14);
        }
        ptr14 = 0;
        unk18 = 0;
        unk1C = 0;
        std::list<int>* l = &lst;
        l->clear();
        operator_delete(l->tail);
        l->tail = 0;
    }
};

class XMLAttributes : public XMLAttributesBase {
public:
    int pad20[2];
    std::wstring w28;
    std::wstring w44;
    ~XMLAttributes();
};
}

// FUNCTION: 0x004847A0
XMLParser2::XMLAttributes::~XMLAttributes()
{
}
