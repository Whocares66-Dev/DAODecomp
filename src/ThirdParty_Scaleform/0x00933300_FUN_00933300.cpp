// Scalar deleting destructor of a GASExecuteTag-derived tag (GASDoAction): releases the held object, then optionally frees.
struct GASRefTarget;
struct GASRefVtbl {
    void* slot0;
    void (__fastcall *release)(GASRefTarget* self, int arg);
};
struct GASRefTarget {
    int unk0;
    int unk4;
    GASRefVtbl* vt;
};

struct GASExecuteTag {
    virtual ~GASExecuteTag() throw() {}
};

struct GASRefHolder {
    GASRefTarget* p;
    __forceinline ~GASRefHolder() throw()
    {
        if (p)
            p->vt->release(p, 0);
    }
};

struct GASDoAction : GASExecuteTag {
    GASRefHolder held;
};

// FUNCTION: 0x00933300 GASDoAction::`scalar deleting destructor'
GASDoAction* Make()
{
    return new GASDoAction;
}
