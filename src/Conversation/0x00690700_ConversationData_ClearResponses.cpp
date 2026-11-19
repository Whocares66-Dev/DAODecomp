// Candidate for 0x00690700 ConversationData::ClearResponses. Check: python tools/daocheck.py <this file>

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class ResponsesAttr {
public:
    int pad[7];   // 0x1C bytes
    void* GetAddress_0xC();
};

class BoolAttr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void SetValue(char v);  // slot 21
};

class ConversationData {
public:
    int pad0[0x2A];                 // +0x00 .. +0xA7
    ResponsesAttr responses;        // +0xA8
    BoolAttr responsesReady;        // +0xC4
    void ClearResponses();
};

// FUNCTION: 0x00690700
void ConversationData::ClearResponses()
{
    ((ECBase::ECDynArray<int>*)responses.GetAddress_0xC())->DestroyAll(0);
    responsesReady.SetValue(0);
}
