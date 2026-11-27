#include "MessageFloaty.h"
#include "CCObject.h"

// VC8 uses the base implementations here to track which registers the calls preserve.
__declspec(noinline) Floaty::Floaty() : unk28(0) { }

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = obj;
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    ClearUnk40();
}

#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
template<> void std::vector<int>::push_back(const int& value);
template<> void std::vector<float>::push_back(const float& value);
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString& value);

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageIDs;

extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateMessageStrings;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateMessageStyles;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageColours;

extern ECBase::ECDynArray<float> g_floatyBatchUpdateMessageDurations;

// From src/GUI/0x007645E0_MessageFloaty_MessageFloaty.cpp
// FUNCTION: 0x007645E0
MessageFloaty::MessageFloaty()
{
}

// From src/GUI/0x007645F0_MessageFloaty_IsKind.cpp
// FUNCTION: 0x007645F0
bool MessageFloaty::IsKind(int kind)
{
    return kind == 2;
}

// From src/GUI/0x00764600_MessageFloaty_HasStyle.cpp
// FUNCTION: 0x00764600
bool MessageFloaty::HasStyle(int style)
{
    return style == unk50;
}

// From src/GUI/0x00764A80_MessageFloaty_Init.cpp
// FUNCTION: 0x00764A80
void MessageFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk1C = 4.0f;
    if (announce) {
        QueueCreate(1);
    }
}

// From src/GUI/0x00765120_MessageFloaty_SetMessage.cpp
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
                CCObject* object = static_cast<CCObject*>(this->target);
                *reinterpret_cast<__m128*>(&this->Floaty::unk30) = object->position.v;
                void* volatile& targetAfterPosition = unk10;
                double t = static_cast<CCObject*>(targetAfterPosition)->GetHeight(false) + 0.10000000149011612;
                this->flag22 = 1;
                this->unk38 = (float)(t + this->unk38);
            }
            goto done;
        }
    }
    this->duration = (float)(duration + 2.0);
done:
    g_floatyBatchUpdateMessageIDs.push_back(unk14);
    g_floatyBatchUpdateMessageStrings.push_back(*reinterpret_cast<const ECBase::ECString*>(text));
    g_floatyBatchUpdateMessageStyles.push_back(style);
    g_floatyBatchUpdateMessageColours.push_back(colour);
    g_floatyBatchUpdateMessageDurations.push_back(duration);
}
