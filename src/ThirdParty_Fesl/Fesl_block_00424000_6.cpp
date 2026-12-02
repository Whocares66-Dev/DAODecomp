#include <string.h>
#include <stdio.h>
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "TransactorImpl.h"

// The FESL system-transaction handler (vftable 0x00AE3A20, built by 0x00427400).
struct FUN_00427090
{
    void Call(void *value);
};

// FUNCTION: 0x00424F10
int TransactorImpl::FUN_00424F10(const Fesl::FeslUnknown_0041F960 &other)
{
    unsigned length = strlen(other.GetData()) + 1;
    Fesl::FeslUnknown_0041F960 *copy =
        static_cast<Fesl::FeslUnknown_0041F960 *>(list.Append(length + sizeof(Fesl::FeslUnknown_0041F960)));
    *copy = other;
    char *text = reinterpret_cast<char *>(copy + 1);
    copy->AttachBuffer(text);
    strncpy(text, other.GetData(), length);
    return 0;
}

// FUNCTION: 0x00426F60
Fesl::FeslUnknown_00422640::~FeslUnknown_00422640()
{
    Reset();
}

// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void *value, FUN_00427090 *context)
{
    context->Call(value);
}

// Formats and reports an assertion, then invokes the optional callback.
// FUNCTION: 0x00427630
int Fesl::Debug::vf18(const char *expr, const char *file, int line)
{
    int buffer[96];
    sprintf((char *)buffer, "assert '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    Write((char *)buffer);
    if (FeslUnknown_0041CB10::GetInstance()->vf04(6, 0, 0))
    {
        FeslUnknown_0041CB10::GetInstance()->vf18(line, reinterpret_cast<int>(""), reinterpret_cast<int>(file),
                                                  reinterpret_cast<int>(expr), reinterpret_cast<int>(expr));
    }
    if (flushCallback)
        reinterpret_cast<void(__cdecl *)(const char *, const char *, int)>(flushCallback)(expr, file, line);
    return 0;
}
