#include "GRefCountBaseImpl.h"
// These independently recovered headers each contain their own base declarations.
namespace StateHeader {
#include "GFxState.h"
}
namespace EditorHeader {
#include "GFxTextEditorKit.h"
}
namespace ClipboardHeader {
#include "GFxTextClipboard.h"
}
namespace KeyMapHeader {
#include "GFxTextKeyMap.h"
}
using StateHeader::GFxState;
using EditorHeader::GFxTextEditorKit;
using ClipboardHeader::GFxTextClipboard;
using KeyMapHeader::GFxTextKeyMap;

struct RefCountOps {
    void (__thiscall *AddRef)(GRefCountBaseImpl*);
    void (__fastcall *Release)(GRefCountBaseImpl*, int);
};

class GFxStateBag {
public:
    virtual GFxStateBag* vfunction1();
    virtual void vf04();
    virtual void vf08();
    virtual GFxState* GetState(int type);
};

struct GFxMovieRoot {
    char pad00[0x10];
    GFxStateBag stateBag;
};

struct GFxEditTextCharacterDef {
    char pad00[0x50];
    unsigned short flags;
};

class GFxEditHost {
public:
    char pad00[0x11c];
    GFxTextEditorKit* kit;
    GFxTextEditorKit* GetKit();
};

class GFxEditTextCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual GFxMovieRoot* vfunction17();
    char pad04[0x94];
    GFxEditTextCharacterDef* definition;
    GFxEditHost* host;
    char padA0[0x25];
    unsigned char unkC5;

    GFxTextEditorKit* FUN_00920760();
};

template<class T>
static __forceinline void releaseState(T* state)
{
    if (state) {
        GRefCountBaseImpl* base = reinterpret_cast<GRefCountBaseImpl*>(state);
        reinterpret_cast<RefCountOps*>(base->unk8)->Release(base, 0);
    }
}

template<class T>
static __forceinline void assignState(EditorHeader::ObjPtr<EditorHeader::Obj>& slot, T* state)
{
    if (state) {
        GRefCountBaseImpl* base = reinterpret_cast<GRefCountBaseImpl*>(state);
        reinterpret_cast<RefCountOps*>(base->unk8)->AddRef(base);
    }
    releaseState(slot.p);
    slot = reinterpret_cast<EditorHeader::Obj*>(state);
}

// Initializes the editor kit with the definition flags, text clipboard and key map on first use.
// FUNCTION: 0x00920760
GFxTextEditorKit* GFxEditTextCharacter::FUN_00920760()
{
    GFxTextEditorKit* kit = host->kit;
    if (!kit) {
        kit = host->GetKit();
        if ((definition->flags & 0x08) ? true : false)
            kit->unk64 |= 1;
        if ((definition->flags & 0x20) ? true : false)
            kit->unk64 |= 2;

        GFxTextClipboard* clipboard = reinterpret_cast<GFxTextClipboard*>(
            vfunction17()->stateBag.vfunction1()->GetState(0x17));
        assignState(kit->unk14, clipboard);
        GFxTextKeyMap* keyMap = reinterpret_cast<GFxTextKeyMap*>(
            vfunction17()->stateBag.vfunction1()->GetState(0x18));
        assignState(kit->unk18, keyMap);

        if (unkC5 & 1)
            kit->unk64 |= 4;
        else
            kit->unk64 &= ~4;

        releaseState(keyMap);
        releaseState(clipboard);
    }
    return kit;
}
