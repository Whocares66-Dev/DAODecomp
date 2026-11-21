class GRenderer {
public:
    virtual ~GRenderer();
    virtual void GetRenderCaps();
    virtual void CreateTexture();
    virtual void BeginFrame();
    virtual void vf10();
    virtual void BeginDisplay();
    virtual void EndDisplay();
    virtual void SetMatrix();
    virtual void SetUserMatrix();
    virtual void SetCxform();
    virtual void PushBlendMode(int);
    virtual void PopBlendMode();
    virtual void vf30();
    virtual void vf34();
    virtual void SetVertexData();
    virtual void SetIndexData();
    virtual void ReleaseCachedData();
    virtual void DrawIndexedTriList();
    virtual void DrawLineStrip();
    virtual void LineStyleDisable();
    virtual void LineStyleColor();
    virtual void FillStyleDisable();
    virtual void FillStyleColor();
    virtual void FillStyleBitmap();
    virtual void FillStyleGouraud();
    virtual void DrawBitmaps();
    virtual void BeginSubmitMask(int);
    virtual void EndSubmitMask();
    virtual void DisableMask();
};
class GFxCharacter {
public:
    virtual ~GFxCharacter();
    virtual void vf04();
    virtual void vf08();
    virtual char vf0C();
    virtual int vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void GetTopMostMouseEntity();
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
    virtual void vf60(int*);
    virtual void vf64();
    virtual void vf68();
    virtual void OnEvent();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void PropagateMouseEvent();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual char vf98();
    int pad4[5];
    int unk18;
    int pad1C[19];
    unsigned short unk68;
    unsigned char unk6A;
};

void __fastcall FUN_009D69C0(int*, void*, int*);
void __fastcall FUN_009D6A40(int*);
// Renders display-list characters, applying clip masks and per-character blend modes.
// FUNCTION: 0x009DAEB0
void __fastcall FUN_009DAEB0(int* self, void*, unsigned index) {
    // The loop index reuses the incoming context pointer's stack slot.
    int* context = (int*)index;
    GRenderer* renderer = *(GRenderer**)(*context + 0x14);
    unsigned maskCount = 0;
    int clipDepth = 0;
    index = 0;
    unsigned count = self[1];
    for (; index < count; ++index) {
        GFxCharacter* item = *(GFxCharacter**)(self[0] + index * 8 + 4);
        if (item->vf0C() &&
            !item->vf98() &&
            !(item->unk6A & 2)) {
            if (maskCount && item->unk18 > clipDepth) {
                --maskCount;
                FUN_009D6A40(context);
            }
            if ((unsigned)context[16] > (unsigned)context[17] && !context[15]) {
                context[15] = 1;
                do {
                    if ((unsigned)context[16] <= 64) {
                        renderer->BeginSubmitMask(2);
                        GFxCharacter* entry = (GFxCharacter*)context[context[16] + 17];
                        entry->vf60(context);
                        renderer->EndSubmitMask();
                        context[context[16] + 17] = 0;
                    }
                    --context[16];
                } while ((volatile unsigned&)context[16] > (unsigned)context[17]);
                --context[15];
            }
            if (item->unk68 > 0 && !context[15]) {
                ((void (__thiscall *)(int*, GFxCharacter*))FUN_009D69C0)(context, item);
                clipDepth = item->unk68;
                ++maskCount;
            } else {
                renderer->PushBlendMode(item->vf10());
                item->vf60(context);
                renderer->PopBlendMode();
            }
        }
    }
    while (maskCount > 0) {
        FUN_009D6A40(context);
        --maskCount;
    }
}

