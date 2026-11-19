namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

struct TlkString {
    unsigned char a;
    int b;
    std::wstring text;
    unsigned char c24;
    unsigned char c25;
    unsigned char c26;
};

class TlkStringAttribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(void* value);
    void* GetAddress_0xC();
    int pad[12];
};

// keeps its own CCPlaceable: C2229 class 'CCPlaceable' has an illegal zero-sized array
class CCPlaceable {
public:
    int pad0[0xD4 / 4];
    TlkStringAttribute nameAttribute;
    int pad1[0x34C / 4];
    TlkStringAttribute placeableName;
    void ForScript_SetLocName(void* locName);
};

// FUNCTION: 0x0074CFC0
void CCPlaceable::ForScript_SetLocName(void* locName)
{
    TlkString* src = (TlkString*)locName;
    nameAttribute.Set(locName);
    TlkString* dst = (TlkString*)placeableName.GetAddress_0xC();
    dst->a = src->a;
    dst->b = src->b;
    dst->text = src->text;
    dst->c24 = src->c24;
    dst->c25 = src->c25;
    dst->c26 = src->c26;
    placeableName.NotifyObservers();
}
