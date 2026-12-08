#pragma once
// SmartData::TokenStringObserver: observes the attribute a token path resolves
// to and keeps the substituted text current. RTTI: vftable 0x00AFFD70 (4
// slots), derived from Messages::Observer (3 slots, 0x14 bytes).
//
// Size 0x44. The exe never allocates a bare TokenStringObserver (no `push N;
// call 0x413660` before its constructors 0x005C7A20 and 0x0072A0C0), but both
// classes derived from it start their own members at +0x44:
// TokenStringReplacer::text44 (structs.csv, 0x005C7F69 lea edi,[esi+0x44] in
// RefreshText) and TokenStringNotifier's first member (0x005C7CB0 stores it at
// +0x44), while this class's last member, elapsed, is 4 bytes at +0x40
// (0x005C7A7A fstp [esi+0x40]); VC8 starts a derived class's members at the end
// of its base, so the base ends at 0x44. structs.csv's 0x1C is the size of the
// `text` member (SmartData::TokenStringObserver, +0x14, std::wstring), not of
// the class.
//
// Virtual slots, from the exe's vftable (RTTI TypeDescriptor -> COL -> vftable
// 0x00AFFD70):
//   0 0x005C7550 TokenStringObserver::OnNotify (overrides Observer's pure slot)
//   1 0x005C7580 TokenStringObserver::OnNotifierDestroyed (overrides Observer's
//   no-op) 2 0x005C7820 TokenStringObserver::`scalar deleting destructor' 3
//   0x005BDCF0 Stub::NoOp: no body of its own. The library names the overrides
//   of this slot differently
//     (TokenStringReplacer::UpdateValue 0x005C8050, TokenStringNotifier::Notify
//     0x005C75A0); this header takes UpdateValue, the name
//     TokenStringReplacer's matched code uses (see TokenStringNotifier.h).
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observer.h"
#include <stddef.h>

namespace ECBase
{
template <class T> class ECDynArray;
}

namespace SmartData
{
class TokenStringObserver : public Messages::Observer
{
  public:
    // 0x005C7A20, ret 8: the first argument goes to the pool string's copy
    // constructor 0x004C2510 on +0x14 (an ECString passed by address), the second
    // is stored as the float at +0x3C (0x005C7A67 fld [esp+0x24], fstp
    // [esi+0x3C])
    TokenStringObserver(const ECBase::ECString *path, float delay);          // 0x005C7A20
    TokenStringObserver(const TokenStringObserver &other); // 0x0072A0C0, ret 4
    virtual void OnNotify(void *attribute);                // slot 0, 0x005C7550
    virtual void OnNotifierDestroyed(void *attribute);     // slot 1, 0x005C7580
    virtual ~TokenStringObserver();                        // slot 2, 0x005C7820 (the body 0x005C7660)
    virtual void UpdateValue();                            // slot 3, Stub::NoOp 0x005BDCF0

    void Refresh();                                // 0x005C7CE0
    void Resolve(Messages::Observable *skipOwner); // 0x005C7AC0, ret 4
    void Update(float dt);                         // 0x005C7CF0, ret 4: adds dt to elapsed (+0x40) and
                                                   // compares with delay (+0x3C)
    void UpdateAll(float dt);                      // 0x005C6430
    static bool s_updateEnabled;                   // 0x00BF9B50: tested first by Update and UpdateAll; the
                                                   // constructor sets the byte after it (0x00BF9B51)
    static ECBase::ECDynArray<void *> s_all;       // 0x00C32628

    ECBase::ECString text;      // +0x14: copy constructor 0x004C2510 at 0x005C7A62 (structs.csv)
    bool resolved;              // +0x30: 0 in the constructor (0x005C7A82); set at the end of
                                // Resolve (0x005C7C80)
    bool dirty;                 // +0x31: 0 in the constructor (0x005C7A85); set by OnNotify
                                // (0x005C7557), tested by Update (0x005C7CFC)
    bool singlePath;            // +0x32: 1 in the constructor (0x005C7A92); tested by
                                // Resolve (0x005C7B11)
    unsigned char pad_0033;     // +0x33: nothing reads or writes it
    IAttribute *finalAttribute; // +0x34: 0 in the constructor (0x005C7A88); the
                                // ResolvePath result stored by Resolve (0x005C7B4B)
    int reserved38;             // +0x38: -1 in the constructor (0x005C7A8B)
    float delay;                // +0x3C: the constructor's float argument (0x005C7A6B); compared
                                // by Update (0x005C7D04)
    float elapsed;              // +0x40: 0.0 in the constructor (0x005C7A7A); accumulated by
                                // Update (0x005C7D0E)
};
typedef char TokenStringObserver_size[sizeof(TokenStringObserver) == 0x44 ? 1 : -1];
typedef char TokenStringObserver_off_text[offsetof(TokenStringObserver, text) == 0x14 ? 1 : -1];
typedef char TokenStringObserver_off_resolved[offsetof(TokenStringObserver, resolved) == 0x30 ? 1 : -1];
typedef char TokenStringObserver_off_singlePath[offsetof(TokenStringObserver, singlePath) == 0x32 ? 1 : -1];
typedef char TokenStringObserver_off_finalAttribute[offsetof(TokenStringObserver, finalAttribute) == 0x34 ? 1 : -1];
typedef char TokenStringObserver_off_reserved38[offsetof(TokenStringObserver, reserved38) == 0x38 ? 1 : -1];
typedef char TokenStringObserver_off_delay[offsetof(TokenStringObserver, delay) == 0x3C ? 1 : -1];
typedef char TokenStringObserver_off_elapsed[offsetof(TokenStringObserver, elapsed) == 0x40 ? 1 : -1];
} // namespace SmartData
