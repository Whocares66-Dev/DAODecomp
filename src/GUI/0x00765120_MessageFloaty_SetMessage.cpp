// Candidate for 0x00765120 MessageFloaty::SetMessage.

#include <xmmintrin.h>

namespace std {
    class wstring;
    template<class T> class vector {
    public:
        void push_back(T value);
    };
}

extern std::vector<void*> g_floatyBatchUpdateMessageIDs;
extern std::vector<std::wstring*> g_floatyBatchUpdateMessageStrings;
extern std::vector<void*> g_floatyBatchUpdateMessageStyles;
extern std::vector<void*> g_floatyBatchUpdateMessageColours;
extern std::vector<float*> g_floatyBatchUpdateMessageDurations;

class Floaty {
public:
    virtual ~Floaty();
    virtual void Init();
    virtual void IsKind();
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage(std::wstring* text, int style, unsigned int colour, float duration);
    virtual void SetIcon();
    virtual void OnSignalDamage();

    int unk4[3];
    void* target;          // +0x10
    int messageId;         // +0x14
    float unk18;
    float duration;        // +0x1C
    char unk20[2];
    unsigned char flag22;  // +0x22
    int unk24[3];
    int unk30[2];          // +0x30
    float unk38;           // +0x38
    int unk3C[5];
    int style50;           // +0x50
};

class MessageFloaty : public Floaty {
public:
    virtual void SetMessage(std::wstring* text, int style, unsigned int colour, float duration);
};

typedef float (__thiscall *SlotFn)(void*, int);

// FUNCTION: 0x00765120
void MessageFloaty::SetMessage(std::wstring* text, int style, unsigned int colour, float duration)
{
    this->style50 = style;
    if ((unsigned int)style > 0) {
        if ((unsigned int)style > 2) {
            if (style == 3) {
                this->duration = 0.0f;
                duration = 2147483648.0f;
                goto done;
            }
        } else {
                this->duration = 1.25f;
            if (this->target != 0) {
                *(__m128*)&this->unk30[0] = *(__m128*)((char*)this->target + 0x120);
                void* volatile* vt = (void* volatile*)&this->target;
                void* tgt = *vt;
                double t = ((SlotFn)(*(void***)tgt)[0x1b0 / 4])(tgt, 0) + 0.10000000149011612;
                this->flag22 = 1;
                this->unk38 = (float)(t + this->unk38);
            }
            goto done;
        }
    }
    this->duration = (float)(duration + 2.0);
done:
    g_floatyBatchUpdateMessageIDs.push_back(&this->messageId);
    g_floatyBatchUpdateMessageStrings.push_back(text);
    g_floatyBatchUpdateMessageStyles.push_back(&style);
    g_floatyBatchUpdateMessageColours.push_back(&colour);
    g_floatyBatchUpdateMessageDurations.push_back(&duration);
}
