template<class T> struct GPoint;
struct GFxSprite;
struct Interface {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual bool unk0C(GPoint<float>* point, unsigned flags, GFxSprite* sprite);
};
struct Obj {
    int pad[4];
    Interface* unk10;
    bool FUN_009DBC80(bool);
    bool FUN_009DBE40(GPoint<float>* point, unsigned flags, GFxSprite* sprite);
};
// Updates the object state, then forwards the point, flags, and sprite to slot 3 of the object at +0x10.
// FUNCTION: 0x009DBE40
bool Obj::FUN_009DBE40(GPoint<float>* point, unsigned flags, GFxSprite* sprite) {
    FUN_009DBC80(true);
    return unk10->unk0C(point, flags, sprite);
}
