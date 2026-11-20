extern const wchar_t DAT_00ADEF14[];

typedef struct {
    wchar_t* text;
    unsigned length;
    void FUN_0090F1E0(void*, unsigned);
    __forceinline const wchar_t* Get() { return text ? text : DAT_00ADEF14; }
} StringData;

typedef struct {
    virtual void vf00();
    virtual void vf04(const wchar_t*, unsigned);
    int pad04[4];
    StringData data;
    void FUN_0091FFD0(void*, unsigned);
} ScaleformObject;

// Updates the string and passes its contents and length to the virtual callback.
// FUNCTION: 0x0091FFD0
void ScaleformObject::FUN_0091FFD0(void* p, unsigned n)
{
    data.FUN_0090F1E0(p, n);
    unsigned length = data.length;
    vf04(data.Get(), length);
}

