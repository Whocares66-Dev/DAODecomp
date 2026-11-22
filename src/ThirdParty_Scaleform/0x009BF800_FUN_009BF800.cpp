template<class T> struct GPoint {
    T x, y;
    GPoint() {}
    GPoint(T px, T py) : x(px), y(py) {}
    GPoint(const GPoint<T>& p) : x(p.x), y(p.y) {}
    GPoint<T>& operator=(const GPoint<T>& p) { x = p.x; y = p.y; return *this; }
};
struct GMatrix2D {
    float m[6];
    GMatrix2D() { SetIdentity(); }
    void SetIdentity();
    void Transform(GPoint<float>*, const GPoint<float>&) const;
};
struct GFxCharacter {};
struct AnonymousThis { void FUN_0097B040(GMatrix2D*); };
struct GFxMovieRoot {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual unsigned v49();
    char pad[0x20];
    AnonymousThis* unk24;
    char pad28[0x8f8 - 0x28];
    struct Entry {
        char pad[0x20];
        GPoint<float> point;
        char pad28[8];
        GPoint<float> GetLastPosition() const { return point; }
    } entries[4];
    const Entry* GetMouseState(unsigned idx) const {
        if (idx >= 4) return 0;
        return &entries[idx];
    }
    GFxCharacter* GetTopMostEntity(const GPoint<float>&, bool, GFxCharacter*);
};
struct Value {
    char type;
    void FUN_00983360();
    bool FUN_00982F20(char*);
    double FUN_00983A20(char*);
    void FUN_00983EA0(GFxCharacter*);
};
struct State {
    char pad[4];
    Value* result;
    char pad8[0x10];
    char* context;
    int count;
    Value* FUN_00983430(unsigned);
};
GFxMovieRoot* __fastcall FUN_00930D10(char*);
double FUN_00920140(double);

// Selects the topmost entity at a pointer position or supplied coordinates.
// FUNCTION: 0x009BF800
void FUN_009BF800(State* s) {
    Value* result = s->result;
    result->FUN_00983360();
    result->type = 0;
    GFxMovieRoot* root = FUN_00930D10(s->context);
    unsigned index = 0;
    bool flag = true;
    bool useMouse = true;
    if (s->count >= 1) {
        if (s->FUN_00983430(0)->type == 2) {
            flag = s->FUN_00983430(0)->FUN_00982F20(s->context);
            if (s->count >= 2)
                index = (unsigned int)s->FUN_00983430(1)->FUN_00983A20(s->context);
        } else if (s->count == 1) {
            index = (unsigned int)s->FUN_00983430(0)->FUN_00983A20(s->context);
        } else if (s->count >= 2) {
            if (s->count >= 3)
                flag = s->FUN_00983430(2)->FUN_00982F20(s->context);
            useMouse = false;
        }
    }
    GPoint<float> point;
    if (useMouse) {
        if (index >= root->v49()) return;
        const GFxMovieRoot::Entry* entry = root->GetMouseState(index);
        point = entry->GetLastPosition();
    } else {
        float x = (float)FUN_00920140(s->FUN_00983430(0)->FUN_00983A20(s->context));
        float y = (float)FUN_00920140(s->FUN_00983430(1)->FUN_00983A20(s->context));
        AnonymousThis* obj = root->unk24;
        if (!obj) return;
        GMatrix2D matrix;
        obj->FUN_0097B040(&matrix);
        matrix.Transform(&point, GPoint<float>(x, y));
    }
    GFxCharacter* hit = root->GetTopMostEntity(point, flag, 0);
    if (hit)
        s->result->FUN_00983EA0(hit);
}
