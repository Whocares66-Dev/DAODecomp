namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetDwordField(void* field, const unsigned int* v);
};
}

class GraphicsStructures {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(void* variant);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(void* lightmaps);

    static void __stdcall WriteVertexDeclaratorElement(void* element, void* flatRef);
};

// FUNCTION: 0x00598ED0
void __stdcall GraphicsStructures::WriteVertexDeclaratorElement(void* element, void* flatRef)
{
    Gff4::FlatRef* ref = (Gff4::FlatRef*)flatRef;
    unsigned int* e = (unsigned int*)element;
    int buf[4];
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5a), e);
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5b), e + 1);
    unsigned int v = e[2];
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5c), &v);
    v = e[3];
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5d), &v);
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5e), e + 4);
    ref->SetDwordField(ref->GetTemplateView(buf)->FindFieldById(0x1f5f), e + 5);
}
