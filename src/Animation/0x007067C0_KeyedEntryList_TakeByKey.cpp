struct Releasable {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27(int flag);
};

struct KeyedEntry {
    unsigned key;
    Releasable* obj;
    unsigned value;
};

class KeyedEntryList {
public:
    void GetFirstAndLast(void* outFirst, void* outLast);
    void RemoveValue(void* value);
    static KeyedEntryList s_entries;
    static void* TakeByKey(unsigned key, unsigned* extra);
};

// FUNCTION: 0x007067C0
void* KeyedEntryList::TakeByKey(unsigned key, unsigned* extra)
{
    KeyedEntry* first;
    KeyedEntry* last;
    s_entries.GetFirstAndLast(&first, &last);
    KeyedEntry* e = first;
    KeyedEntry* end = last;
    while (e < end) {
        if (e->key == key) {
            *extra = e->value;
            Releasable* obj = e->obj;
            s_entries.RemoveValue(e);
            if (obj != 0) {
                obj->vf27(1);
            }
            return obj;
        }
        ++e;
    }
    return 0;
}
