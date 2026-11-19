namespace Gff4 {

struct TemplateView {
    void* FindFieldById();
};

struct FlatRef {
    TemplateView* GetTemplateView(void* out, unsigned int fieldId, void* structRef);
    void SetStructRefField(void* field);
    void SetStructRefFieldById(unsigned int fieldId, void* structRef);
};

}

struct FlatRefLocal {
    int v[4];
};

// FUNCTION: 0x00597A20
void Gff4::FlatRef::SetStructRefFieldById(unsigned int fieldId, void* structRef) {
    FlatRefLocal local;
    TemplateView* view = GetTemplateView(&local, fieldId, structRef);
    void* field = view->FindFieldById();
    SetStructRefField(field);
}
