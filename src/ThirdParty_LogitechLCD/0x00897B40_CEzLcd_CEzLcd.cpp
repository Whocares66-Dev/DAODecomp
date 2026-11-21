// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
// The original constructor's FuncInfo has EHFlags 0 (asynchronous cleanup).
class CEzLcdPage;
class CLCDOutput {
public:
    CLCDOutput();
    virtual ~CLCDOutput();
    int pad[0xCC / 4];
};
namespace std {
template<class T> struct vector {
    int unk0;
    T *first, *last, *end;
    vector() : first(0), last(0), end(0) {}
    
    ~vector() { _Tidy(); }
    void _Tidy();
};
}
class CEzLcd {
public:
    virtual void vfunction1(unsigned);
    virtual void vfunction2(unsigned);
    CEzLcd();
    int unk4, unk8;
    wchar_t name[260];
    CLCDOutput lcdOutput;
    CEzLcdPage* page;
    std::vector<CEzLcdPage*> pages;
    int pageCount;
};
// FUNCTION: 0x00897B40
CEzLcd::CEzLcd() { pageCount = 0; }

