// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"

void FUN_00420510(int count, const char *input, char *output); // 0x00420510, src/ThirdParty_Fesl/Base64.cpp

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

namespace Fesl
{

// FUNCTION: 0x004244C0
FeslUnknown_0041F960::~FeslUnknown_0041F960()
{
    FUN_0041F960();
}

// FUNCTION: 0x00424530
char *FeslUnknown_0041F960::FUN_00424530(char *output, unsigned size)
{
    if (first != 0)
    {
        if (output == 0 || size < length)
            return 0;
        {
            Chunk *chunk = first;
            do
            {
                Chunk *next = chunk->next;
                FUN_00420510(chunk->used, reinterpret_cast<const char *>(chunk + 1), output);
                chunk = next;
            } while (chunk != 0);
            return output;
        }
    }
    return 0;
}

} // namespace Fesl

// FUNCTION: 0x00424EC0
void TransactorImpl::FUN_00424EC0(int a, int b, int c, int d)
{
    Fesl::MemberCallback callback(reinterpret_cast<Fesl::MemberCallback::PlainCallback>(b));
    FUN_004305B0(reinterpret_cast<Fesl::FeslUnknown_0041F960 *>(a), callback, reinterpret_cast<void *>(c), d);
}

// Formats a "verify ... failed" message and logs it.
// FUNCTION: 0x00427710
int Fesl::Debug::vf1C(const char *expr, const char *file, int line)
{
    int buf[96];
    sprintf((char *)buf, "verify '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    if (FeslUnknown_0041CB10::GetInstance()->vf04(6, 0, 0))
    {
        FeslUnknown_0041CB10::GetInstance()->vf18(line, reinterpret_cast<int>(""), reinterpret_cast<int>(file),
                                                  reinterpret_cast<int>(expr), reinterpret_cast<int>(expr));
    }
    Write((char *)buf);
    return 0;
}
