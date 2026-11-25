#pragma once
#include <string>
#include <stddef.h>
#include "Messages/Observer.h"

namespace SmartData {
// Observes the attribute a token path resolves to and keeps the substituted text current.
// Messages::Observer is 0x14 bytes (vftable + the observed-list vector); members proven up to +0x44.
class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delayTime);  // 0x005C7A20
    TokenStringObserver(const TokenStringObserver& other);  // 0x0072A0C0
    virtual void OnNotify(void* message);  // override slot 0, 0x005C7550
    virtual void OnNotifierDestroyed(void* attribute);  // override slot 1, 0x005C7580
    virtual ~TokenStringObserver();  // slot 2, 0x005C7820
    virtual void UpdateValue();  // new slot 3 (named after SmartData::TokenStringReplacer::UpdateValue)

    void Refresh();  // 0x005C7CE0
    void Resolve(Messages::Observable* skipOwner);  // 0x005C7AC0
    void Update(float dt);  // 0x005C7CF0
    static void UpdateAll(float dt);  // 0x005C6430

    std::wstring text;  // +0x14
    bool resolved;  // +0x30
    bool dirty;  // +0x31
    bool singlePath;  // +0x32
    void* finalAttribute;  // +0x34 (SmartData::IAttribute*)
    int unk38;
    float delay;  // +0x3C
    float elapsed;  // +0x40
};
typedef char chk_TokenStringObserver_text[offsetof(TokenStringObserver, text) == 0x14 ? 1 : -1];
typedef char chk_TokenStringObserver_resolved[offsetof(TokenStringObserver, resolved) == 0x30 ? 1 : -1];
typedef char chk_TokenStringObserver_final[offsetof(TokenStringObserver, finalAttribute) == 0x34 ? 1 : -1];
typedef char chk_TokenStringObserver_elapsed[offsetof(TokenStringObserver, elapsed) == 0x40 ? 1 : -1];
}
