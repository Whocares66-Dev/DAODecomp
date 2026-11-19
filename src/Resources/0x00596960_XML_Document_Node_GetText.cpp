namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class XML_Document_Node {
public:
    int pad[0x13];
    std::wstring text;  // at +0x4c
    void* GetText(void* result);
};

// FUNCTION: 0x00596960
void* XML_Document_Node::GetText(void* result)
{
    volatile int state;
    std::wstring* r = (std::wstring*)result;
    state = 0;
    r->wstring_copy(&this->text);
    return result;
}
