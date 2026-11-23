#include <intrin.h>
#pragma intrinsic(_ReadBarrier)
#include "SmartData/IAttribute.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unk0C;
    static T s_default;
    void* operator=(void* other);
    __forceinline unsigned int count() const { return first == 0 ? 0 : last-first; }
    __forceinline T& checked(unsigned int i) { if (!(i < count())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned int i) { if (i < count()) return checked(i); return s_default; }

};
template <class T> T ECDynArray<T>::s_default;
}

namespace std {
template <>
struct vector<unsigned int> {
    typedef unsigned int T;
    int unk0;
    T* first;
    T* last;
    int unk0C;
    unsigned int size();
    __forceinline unsigned int count() const { return first == 0 ? 0 : last-first; }
    __forceinline T& checked(unsigned int i) { if (!(i < count())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned int i) { if (i < count()) return checked(i); return ECBase::ECDynArray<T>::s_default; }

};
}

namespace Gff4 {
// StructReader.h conflicts with the verified ImageView.h and TemplateView.h.
class StructReader {
public:
    ImageHeader* image;
    unsigned int imageSize;
    int unk8;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
class GenericRef {
public:
    ImageHeader* image;
    unsigned int imageSize;
    int idx;
    unsigned int field;
    __forceinline GenericRef(ImageHeader* img, unsigned sz, int offset, unsigned type) { image = img; imageSize = sz; idx = offset; field = type; }
    StructReader* GetStructReader(StructReader* out);
};
}

class CutscenePlayer {
public:
    char pad0[0x11C];
    bool playUntilVoCompletes;
};

class Conversation {
public:
    char pad0[0x20];
    Gff4::ImageView dlgData;
};

class Response;
namespace SmartData {
class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void SetValue(T value);
    int pad[sizeof(T) == 1 ? 3 : 6];
};
}

class ConversationData {
public:
    int pad0[0x2A];                 // +0x00 .. +0xA7
    SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup<Response>, SmartData::InternalStorage, SmartData::ObserverNotification> responses;        // +0xA8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> responsesReady;        // +0xC4
    int pad1[5];                // to sizeof 0xE8
    void ClearResponses();
};

class GameModeDialog {
public:
    char pad0[0x84];
    ConversationData conversationData;               // +0x84
    char pad1[0x1A4 - 0x16C];
    ECBase::ECDynArray<unsigned int> offeredReplies; // +0x1A4
    bool continueWaitsForClick;                      // +0x1B4
    char pad2[0x1C8 - 0x1B5];
    Conversation* conversation;                      // +0x1C8
    char pad3[0x208 - 0x1CC];
    CutscenePlayer* lineCutscene;                    // +0x208
    void AddResponse(int replyIndex);
    void ShowResponses(std::vector<unsigned int>* replies, unsigned int continueWaits);
};

// FUNCTION: 0x00690B70
void GameModeDialog::ShowResponses(std::vector<unsigned int>* replies, unsigned int continueWaits)
{
    conversationData.ClearResponses();
    offeredReplies.operator=(replies);
    continueWaitsForClick = *(bool*)&continueWaits;
    if (lineCutscene != 0 && !lineCutscene->playUntilVoCompletes) {
        continueWaitsForClick = false;
    }
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    for (; i < replies->size(); ++i) {
            if (replies->At(i) == 0xffffffff) {
                break;
            }
            unsigned int id = replies->At(i);
            *(unsigned char*)&continueWaits = 0;
            Gff4::StructReader root;
            conversation->dlgData.GetRootStructReader(&root);
            int tvBuf[4];
            void* fld = root.GetTemplateView(tvBuf)->FindFieldById(0x2ee2);
            int ofs;
            int listPtr;
            Gff4::ImageHeader* gImage;
            unsigned int gSize;
            if (fld == 0 || (ofs = *(int*)((char*)root.dataPtr + *(int*)((char*)fld + 8))) == -1) {
                listPtr = 0;
                gImage = 0;
                gSize = 0;
            } else {
                listPtr = (int)root.image + ofs + root.image->dataBase;
                gImage = root.image;
                gSize = root.imageSize;
            }
            int offset = *(int*)(listPtr + 8 + id * 8);
            _ReadBarrier();
            Gff4::StructReader sub;
            Gff4::GenericRef(gImage, gSize, offset, *(unsigned short*)(listPtr + 4 + id * 8)).GetStructReader(&sub);
            int tvBuf2[4];
            void* fld2 = sub.GetTemplateView(tvBuf2)->FindFieldById(0x2fb7);
            unsigned char ok = sub.ReadByte(fld2, (unsigned char*)&continueWaits);
            if (ok != 0) {
                AddResponse(replies->At(i));
                continueWaits = offeredReplies.At(i);
                for (unsigned int k = i; k > 0; k--) {
                    offeredReplies.At(k) = offeredReplies.At(k - 1);
                }
                offeredReplies.At(0) = continueWaits;
                found = i;
                break;
            }
    }
    i = 0;
    for (; i < replies->size(); ++i) {
            if (i != found) {
                AddResponse(replies->At(i));
            }
    }
    conversationData.responses.NotifyObservers();
    conversationData.responsesReady.SetValue(1);
}
