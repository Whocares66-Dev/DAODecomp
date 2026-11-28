namespace std
{
class wstring
{
  public:
    wstring(const char *text);
    ~wstring();
    wstring &operator=(const wstring &other);
    int unk0;
    wchar_t *data4;
    int unk8[4];
    unsigned int capacity18;
};
} // namespace std

class ShapeBase
{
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
    virtual void vf24();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual const char *vf70();
    virtual const char *GetShapeText();
};

class Physics
{
  public:
    ShapeBase *shape0;
    void *GetShapeName(std::wstring *outWString);
};

// FUNCTION: 0x0081CC30
void *Physics::GetShapeName(std::wstring *outWString)
{
    if (shape0 != 0)
    {
        const char *text = shape0->GetShapeText();
        std::wstring tmp(text);
        *outWString = tmp;
        return outWString;
    }
    wchar_t *p;
    if (outWString->capacity18 >= 8)
    {
        p = outWString->data4;
    }
    else
    {
        p = (wchar_t *)&outWString->data4;
    }
    *p = 0;
    return outWString;
}
