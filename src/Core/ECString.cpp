#include "../../include/ECBase/ECString.h"

__declspec(noinline) std::basic_string<wchar_t>::basic_string() {
    _Myres = 7;
    _Mysize = 0;
    buffer[0] = 0;
}

// From src/Core/0x004C0A10_ECBase_ECString_ToInt64.cpp
// FUNCTION: 0x004C0A10
unsigned long long ECBase::ECString::ToInt64()
{
    unsigned cap = layout().capacity18;
    wchar_t* end = (cap >= 8 ? *(wchar_t**)&layout().data4 : (wchar_t*)&layout().data4) + layout().unk14;
    wchar_t* s = cap >= 8 ? *(wchar_t**)&layout().data4 : (wchar_t*)&layout().data4;
    return __wcstoui64(s, &end, 0);
}

// From src/Core/0x004C0A50_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0A50
bool ECBase::ECString::EqualsNoCase(ECString* other)
{
    unsigned n = layout().unk14;
    if (n != (unsigned)other->layout().unk14)
        return false;
    const wchar_t* b;
    if (other->layout().capacity18 >= 8)
        b = *(const wchar_t**)&other->layout().data4;
    else
        b = (const wchar_t*)&other->layout().data4;
    const wchar_t* a;
    if (layout().capacity18 >= 8)
        a = *(const wchar_t**)&layout().data4;
    else
        a = (const wchar_t*)&layout().data4;
    return WideEqualNoCase(a, b, n);
}

// From src/Core/0x004C0AA0_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0AA0
bool ECBase::ECString::EqualsNoCase(const wchar_t* str)
{
    if (str == 0)
        str = s_emptyChars;
    if (layout().unk14 != wcslen(str))
        return false;
    return WideEqualNoCase(c_str(), str, layout().unk14);
}

// From src/Core/0x004C0B00_ECBase_ECString_PrefixEqualsNoCase.cpp
// FUNCTION: 0x004C0B00
bool ECBase::ECString::PrefixEqualsNoCase(ECString* other, unsigned n)
{
    unsigned len = layout().unk14;
    if (len < n) {
        if (len == (unsigned)other->layout().unk14)
            n = len;
        else
            return false;
    } else {
        if ((unsigned)other->layout().unk14 < n)
            return false;
    }
    const wchar_t* b;
    if (other->layout().capacity18 >= 8)
        b = *(const wchar_t**)&other->layout().data4;
    else
        b = (const wchar_t*)&other->layout().data4;
    const wchar_t* a;
    if (layout().capacity18 >= 8)
        a = *(const wchar_t**)&layout().data4;
    else
        a = (const wchar_t*)&layout().data4;
    return WideEqualNoCase(a, b, n);
}

// From src/Core/0x004C0B60_ECBase_ECString_EqualsNoCase_constwchar_t_unsignedint.cpp
// FUNCTION: 0x004C0B60
bool ECBase::ECString::EqualsNoCase(const wchar_t* s, unsigned count)
{
 if (!s) s = s_emptyChars;
 unsigned len = layout().unk14;
 unsigned n = count;

 if (len < n) {
   if (len == wcslen(s)) n = len; else return false;

 } else {
   if (wcslen(s) < n) return false;

 }
 const wchar_t* a;
 if (layout().capacity18 >= 8) a = (const wchar_t*)layout().data4; else a = (const wchar_t*)&layout().data4;
 return WideEqualNoCase(a, s, n);
}

// From src/Core/0x004C0DE0_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0DE0
bool ECBase::ECString::operator==(const ECString& other)
{
    unsigned n = other.layout().unk14;
    const wchar_t* s;
    if (other.layout().capacity18 >= 8)
        s = *(const wchar_t**)&other.layout().data4;
    else
        s = (const wchar_t*)&other.layout().data4;
    int r = ((std::wstring*)this)->compare(0, layout().unk14, s, n);
    return r == 0;
}

// From src/Core/0x004C0E10_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E10
bool ECBase::ECString::operator==(const wchar_t* text) {
    if (!text) text = s_emptyChars;
    return ((std::wstring*)this)->compare(0, layout().unk14, text, wcslen(text)) == 0;
}

// From src/Core/0x004C0E50_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E50
bool ECBase::ECString::operator!=(ECString* other)
{
    unsigned n = other->layout().unk14;
    const wchar_t* s;
    if (other->layout().capacity18 >= 8)
        s = *(const wchar_t**)&other->layout().data4;
    else
        s = (const wchar_t*)&other->layout().data4;
    return ((std::wstring*)this)->compare(0, layout().unk14, s, n) != 0;
}

// From src/Core/0x004C0EC0_ECBase_ECString_EndsWith.cpp
// FUNCTION: 0x004C0EC0
bool ECBase::ECString::EndsWith(void* suffix, unsigned n)
{
    ECString* s = (ECString*)suffix;
    unsigned len = (unsigned)layout().unk14;
    if (len < n) {
        if (len == (unsigned)s->layout().unk14)
            n = len;
        else
            return false;
    } else {
        if ((unsigned)s->layout().unk14 < n)
            return false;
    }
    return FUN_004C0BF0(len - n, n, suffix, (unsigned)s->layout().unk14 - n, n) == 0;
}

// From src/Core/0x004C0FB0_ECBase_ECString_Find.cpp
// FUNCTION: 0x004C0FB0
int ECBase::ECString::Find(const wchar_t* chars, unsigned start)
{
    if (!chars) chars = s_emptyChars;
    if (start > (unsigned)layout().unk14) return -1;
    return FUN_004C03F0(chars, start, wcslen(chars));
}

// From src/Core/0x004C1150_ECBase_ECString_Crc32.cpp
// FUNCTION: 0x004C1150
unsigned int ECBase::ECString::Crc32()
{
return Crc32Wide((void*)c_str(), size());
}

// From src/Core/0x004C25F0_ECBase_ECString_Insert.cpp
// FUNCTION: 0x004C25F0
void ECBase::ECString::Insert(const wchar_t* value, unsigned position)
{
    if (!value) value = s_emptyChars;
    if (position <= textref().size())
        textref().insert(position, value, wcslen(value));
}

// From src/Core/0x004C2AD0_ECBase_ECString_Assign.cpp
// FUNCTION: 0x004C2AD0
ECBase::ECString* ECBase::ECString::Assign(const wchar_t* value)
{
    if (value == 0) {
        value = s_emptyChars;
    }
    textref().assign(value, wcslen(value));
    return this;
}

// From src/Core/0x004C2BF0_ECBase_ECString_AssignUtf8.cpp
// FUNCTION: 0x004C2BF0
void ECBase::ECString::AssignUtf8(const char* s) {
 textref().erase(0, -1);
 if (s && *s) {
  int len = (int)strlen(s);
  if (len > 0) {
   int count = MultiByteToWideChar(65001, 0, s, len, 0, 0);
   if (count > 0) {
    wchar_t* buf = new wchar_t[count + 1];
    if (buf) {
     wmemset(buf, 0, count + 1);
     if (MultiByteToWideChar(65001, 0, s, len, buf, count) > 0) textref().assign(buf);
     delete[] buf;
    }
   }
  }
 }
}

// From src/Core/0x004C2CC0_ECBase_ECString_ToUtf8.cpp
// FUNCTION: 0x004C2CC0
std::string ECBase::ECString::ToUtf8()
{
    int size = 0;
    std::string tmp;
    tmp.erase(0, 0xffffffffu);
    const wchar_t* s = layout().capacity18 >= 8 ? *(const wchar_t**)&layout().data4 : (const wchar_t*)&layout().data4;
    if (s[0] != 0) {
        size = layout().unk14;
        if (size > 0) {
            int len = WideCharToMultiByte(0xfde9, 0, layout().capacity18 >= 8 ? *(const wchar_t**)&layout().data4 : (const wchar_t*)&layout().data4, size, NULL, 0, NULL, NULL);
            if (len > 0) {
                char* buf = (char*)operator_new(len + 1);
                if (buf != 0) {
                    memset(buf, 0, len + 1);
                    s = layout().capacity18 >= 8 ? *(const wchar_t**)&layout().data4 : (const wchar_t*)&layout().data4;
                    len = WideCharToMultiByte(0xfde9, 0, s, size, buf, len, NULL, NULL);
                    if (len > 0)
                        tmp.assign(buf);
                    operator_delete(buf);
                }
            }
        }
    }
    return std::string(tmp.c_str());
}

// From src/Core/0x004C2E50_ECBase_ECString_StartsWith.cpp
// FUNCTION: 0x004C2E50
bool ECBase::ECString::StartsWith(wchar_t* s, unsigned n)
{
    if (!s) s = s_emptyChars;
    wchar_t* str = s;
    unsigned slen;
    unsigned uVar6 = layout().unk14;
    if (uVar6 < n) {
        if (uVar6 == wcslen(str)) n = uVar6;
        else return false;
    } else {
        if (wcslen(str) < n) return false;
    }
    uVar6 = n;
    std::wstring tmp(str);
    ECString* t = (ECString*)&tmp;
    unsigned k = uVar6;
    if ((unsigned)t->layout().unk14 < uVar6)
        k = (unsigned)t->layout().unk14;
    void* tp = t->layout().data4;
    if (t->layout().capacity18 < 8)
        tp = (void*)&t->layout().data4;
    return ((std::wstring*)this)->compare(0, uVar6, (const wchar_t*)tp, k) == 0;
}


#pragma intrinsic(wcslen)
// From src/Core/0x004C2FC0_ECBase_ECString_ReplaceFirst.cpp
// FUNCTION: 0x004C2FC0
int ECBase::ECString::ReplaceFirst(ECString* from, ECString* to, int start)
{
    int r = textref().find(from->textref(), start);
    if (r != -1) {
        textref().replace(r, from->layout().unk14, to->textref());
        return r;
    }
    return -1;
}


// From src/Core/0x004C3000_ECBase_ECString_ReplaceAll.cpp
// FUNCTION: 0x004C3000
void ECBase::ECString::ReplaceAll(ECString* from, ECString* to)
{
    int start = 0;
    int r;
    do {
        r = ReplaceFirst(from, to, start);
        if (r != -1)
            start = to->layout().unk14 + r;
    } while (r != -1);
}

// From src/Core/0x004C3030_ECBase_ECString_Format.cpp
// FUNCTION: 0x004C3030
void __cdecl ECBase::ECString::Format(void* dest, unsigned short* format, ...)
{
    wchar_t buf[1024];
    ECString* self = (ECString*)dest;
    va_list args;
    va_start(args, format);
    unsigned count = 0x400;
    wchar_t* out = buf;
    int n = FID_conflict___vscprintf_p((const wchar_t*)format, args);
    if (n > 0x3ff) {
        count = n + 1;
        out = new wchar_t[count];
    }
    int r = _vswprintf_c_l(out, count, (const wchar_t*)format, 0, args);
    if (r >= 0) {
        self->Assign(out);
        if (out != buf)
            operator_delete(out);
    }
}

#pragma strict_gs_check(on)
// From src/Core/0x004C30F0_ECBase_ECString_Left.cpp
// FUNCTION: 0x004C30F0
ECBase::ECString ECBase::ECString::Left(unsigned n) {
    ECString result;
    unsigned count = textref().length();
    if (n < count)
        count = n;
    result.textref().assign(static_cast<const std::wstring&>(*this).substr(0, count), 0, ~0u);
    return result;
}


// From src/Core/0x004C31A0_ECBase_ECString_Right.cpp
// FUNCTION: 0x004C31A0
ECBase::ECString ECBase::ECString::Right(unsigned n)
{
    ECString result;

    unsigned len = textref().size();
    if (n >= len)
        n = len;
    result.textref().assign(static_cast<const std::wstring&>(*this).substr(len - n, 0xffffffff), 0, 0xffffffff);
    return result;
}


#pragma strict_gs_check(off)
// From src/Core/0x004C3310_ECBase_ECString_Trim.cpp
// FUNCTION: 0x004C3310
std::wstring ECBase::ECString::Trim(void* chars)
{

    unsigned first = FUN_004C10C0(chars, 0);
    unsigned last = FUN_004C1120(chars, -1);
    int count = 1 - (int)first;
    count += (int)last;
    return textref().substr(static_cast<int>(first), count);
}


// From src/Core/0x004C3CF0_ECBase_ECString_RemoveInvalidCharacters.cpp
// FUNCTION: 0x004C3CF0
bool ECBase::ECString::RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation)
{
    bool removed = false;
    if (textref().size() == 0)
        return false;
    unsigned n = textref().size();
    wchar_t allowed[128];
    if (lowercase)
        wcscpy(allowed, L"abcdefghijklmnopqrstuvwxyz0123456789'_-");
    else
        wcscpy(allowed, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    if (addAtDot)
        wcscat(allowed, L"@.");
    if (addPunctuation)
        wcscat(allowed, L".',_- ");
    for (unsigned i = 0; i < n; ++i) {
        if (lowercase && textref()[i] >= L'A' && textref()[i] <= L'Z')
            textref()[i] = textref()[i] + L' ';
        if (!wcschr(allowed, textref()[i])) {
            for (unsigned j = i; j < n; ++j)
                textref()[j] = textref()[j + 1];
            --i;
            --n;
            removed = true;
        }
    }
    if (removed)
        textref().resize(n);
    return removed;
}

// From src/Core/0x004C42B0_ECBase_ECString_ECString.cpp
// FUNCTION: 0x004C42B0
ECBase::ECString::ECString(const char* text, unsigned n) : std::wstring(std::allocator<wchar_t>()) {
    if (text && *text) {
        unsigned count = n;
        for (unsigned i = 0; i < n; ++i) { if (!text[i]) { count = i; break; } }
        std::string value(text, count);
        this->textref().assign(value.begin(), value.end());
    }
}

// From src/Core/0x004C4430_ECBase_ECString_Assign_constchar.cpp
// FUNCTION: 0x004C4430
void ECBase::ECString::Assign(const char* s)
{
    if (!s || !*s) {
        textref().erase();
        return;
    }
    std::string tmp(s);
    textref().assign(tmp.begin(), tmp.end());
}

#pragma inline_depth(0)
// From src/Core/0x004C4C20_ECBase_ECString_Split.cpp
// FUNCTION: 0x004C4C20
void ECBase::ECString::Split(void* delims, void* out)
{
    std::vector<std::wstring>* o = (std::vector<std::wstring>*)out;
    unsigned start = 0;
    int found = FUN_004C1090(delims, 0);
    while (found != -1) {
        if (start < (unsigned)found) {
            o->push_back(std::wstring::substr(static_cast<int>(start), found - static_cast<int>(start)));
        }
        start = found + 1;
        found = FUN_004C1090(delims, start);
    }
    if (start < _Mysize) {
        o->push_back(std::wstring::substr(static_cast<int>(start), -1));
    }
}


#pragma inline_depth(8)
// From src/Core/0x004CA910_ECBase_ECString_HasExtensionOfThree.cpp
// FUNCTION: 0x004CA910
int __stdcall ECBase::ECString::HasExtensionOfThree(const ECString* self) {
    if (self->GetLength() > 4) {
        unsigned idx = self->GetLength() - 4;
        if (self->CharAt(idx) == L'.') return 1;
    }
    return 0;
}

// From src/Core/0x006BF9F0_ECBase_ECString_AssignInt.cpp
// FUNCTION: 0x006BF9F0
void __cdecl ECBase::ECString::AssignInt(int value, ECString* out) {
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

// FUNCTION: 0x00403880 std::basic_ostream<wchar_t,std::char_traits<wchar_t> >::`scalar deleting destructor'
// FUNCTION: 0x004064F0 std::basic_stringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >::`scalar deleting destructor'
// FUNCTION: 0x004E12F0 std::basic_ios<wchar_t,std::char_traits<wchar_t> >::`scalar deleting destructor'
