class CLCDStreamingText
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void ResetUpdate();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual int v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80(const wchar_t *);
    void SetText(const wchar_t *);
};
class CEzLcdPage
{
  public:
    CLCDStreamingText *GetObjectW(int);
    int FUN_008983D0(int, const wchar_t *, int);
};
// Sets the text of a page object when its type supports text.
// FUNCTION: 0x008983D0
int CEzLcdPage::FUN_008983D0(int id, const wchar_t *text, int reset)
{
    CLCDStreamingText *obj = GetObjectW(id);
    if (obj && (obj->v5c() == 1 || obj->v5c() == 0))
    {
        if (obj->v5c() == 1)
        {
            obj->v80(text);
            return 0;
        }
        if (obj->v5c() == 0)
        {
            obj->SetText(text);
            if (reset)
                obj->ResetUpdate();
            return 0;
        }
    }
    return 0x80004005;
}
