// Candidate for 0x00596940 XML_Document_Node::GetName. Check: python tools/daocheck.py <this file>
namespace std {
class wstring {
public:
    wstring(const wstring& other);
};
}

class XML_Document_Node {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    std::wstring XML_Document_Node_data;  // at +0x10
    void* GetName(void* result);
};

// FUNCTION: 0x00596940
void* XML_Document_Node::GetName(void* result)
{
    volatile int state;
    std::wstring* r = (std::wstring*)result;
    state = 0;
    r->std::wstring::wstring(this->XML_Document_Node_data);
    return result;
}
