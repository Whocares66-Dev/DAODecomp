namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

class Stub {
public:
    static bool ReturnFalse();
};

class CCObject {
public:
    int pad0[0x2E];
    ECBase::ECString tagText;
    void DebugTraceByTag(int a, void* tagWstring, int c);
};

// FUNCTION: 0x00695620
void CCObject::DebugTraceByTag(int a, void* tagWstring, int c)
{
    bool bVar1 = tagText.operator==(tagWstring);
    if (bVar1) {
        Stub::ReturnFalse();
    }
}
