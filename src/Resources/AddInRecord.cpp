#include "ECBase/ECString.h"
#include "AddInRecord.h"
#include "EclipseGame.h"
#include "Stub.h"
#include "CClientOptions.h"

// 0x004C3970, the address library's String::ToLowerAscii: __thiscall on an
// ECString (it reads the size at +0x14), the lower-cased copy returned by
// value. ECBase::ECString's member once ECString.h declares it.

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x00486170
AddInRecord::AddInRecord()
    : w00(), w1c(), w38(), w54(), w70(), w8c(), wa8(), wc4(), we0(), wfc(), w118(), w134(), b15e(0), b15f(1), b160(0),
      i164(0), b16c(1), b174(0), b175(0), b176(0), b177(1), i178(0), w17c(), w198(), w1b4(), w1d0(), w1ec(), w208(),
      w224(), w240(), w25c(), w278(), v294(0)
{
}

// FUNCTION: 0x005D8BB0
AddInRecord &AddInRecord::operator=(const AddInRecord &source)
{
    const AddInRecord *s = &source;
    w00 = s->w00;
    w1c = s->w1c;
    w38 = s->w38;
    w54 = s->w54;
    w70 = s->w70;
    w8c = s->w8c;
    wa8 = s->wa8;
    wc4 = s->wc4;
    we0 = s->we0;
    wfc = s->wfc;
    w118 = s->w118;
    w134 = s->w134;
    addInType = s->addInType;
    sortKey = s->sortKey;
    reserved158 = s->reserved158;
    b15c = s->b15c;
    enabled = s->enabled;
    b15e = s->b15e;
    b15f = s->b15f;
    b160 = s->b160;
    i164 = s->i164;
    rootSourceMountCount = s->rootSourceMountCount;
    b16c = s->b16c;
    addInState = s->addInState;
    b174 = s->b174;
    b175 = s->b175;
    b176 = s->b176;
    b177 = s->b177;
    i178 = s->i178;
    w17c = s->w17c;
    w198 = s->w198;
    w1b4 = s->w1b4;
    w1d0 = s->w1d0;
    w1ec = s->w1ec;
    w208 = s->w208;
    w224 = s->w224;
    w240 = s->w240;
    w25c = s->w25c;
    w278 = s->w278;
    v294 = s->v294;
    return *this;
}

// FUNCTION: 0x005D8FD0
AddInRecord::AddInRecord(const AddInRecord &source)
    : w00(source.w00), w1c(source.w1c), w38(source.w38), w54(source.w54), w70(source.w70), w8c(source.w8c),
      wa8(source.wa8), wc4(source.wc4), we0(source.we0), wfc(source.wfc), w118(source.w118), w134(source.w134),
      addInType(source.addInType), sortKey(source.sortKey), reserved158(source.reserved158), b15c(source.b15c),
      enabled(source.enabled), b15e(source.b15e), b15f(source.b15f), b160(source.b160), i164(source.i164),
      rootSourceMountCount(source.rootSourceMountCount), b16c(source.b16c), addInState(source.addInState),
      b174(source.b174), b175(source.b175), b176(source.b176), b177(source.b177), i178(source.i178), w17c(source.w17c),
      w198(source.w198), w1b4(source.w1b4), w1d0(source.w1d0), w1ec(source.w1ec), w208(source.w208), w224(source.w224),
      w240(source.w240), w25c(source.w25c), w278(source.w278), v294(source.v294)
{
}

// FUNCTION: 0x005ECA90
bool AddInRecord::UidEqualsNoCase(void *other)
{
    return ((ECBase::ECString *)&w1c)->ToLowerAscii() ==
           ((ECBase::ECString *)&((AddInRecord *)other)->w1c)->ToLowerAscii();
}

// FUNCTION: 0x005EDDE0
void AddInRecord::CheckGameVersion()
{
    b177 = true;
    EclipseGame *eg = EclipseGame::Get();
    ECBase::ECString s = eg->platform->GetExecutableVersion();
    int i = s.find(L'.', 0) + 1;
    unsigned j = s.find(L'.', i);
    s = s.Left(j);
    double a = w118.WideToFloat();
    int ok = a <= (double)s.WideToFloat();
    b177 = b177 & ok;
}

// FUNCTION: 0x005EDEE0
void *AddInRecord::GetLocalizedText()
{
    ECBase::ECString s(*g_ClientOptions->attr118.GetValueAddress());
    s = ((ECBase::ECString *)&s)->ToLowerAscii();
    if (s == L"fr-fr")
        return &this->w198;
    if (s == L"it-it")
        return &this->w1b4;
    if (s == L"de-de")
        return &this->w1d0;
    if (s == L"es-es")
        return &this->w1ec;
    if (s == L"pl-pl")
        return &this->w208;
    if (s == L"ru-ru")
        return &this->w224;
    if (s == L"pseudo")
        return &this->w240;
    if (s == L"cs-cz")
        return &this->w25c;
    if (s == L"hu-hu")
        return &this->w278;
    return &this->w17c;
}

// FUNCTION: 0x005F2170
bool __stdcall AddInRecord::Less(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}
