#include "../../include/GDelegatedFile.h"

GDelegatedFile::GDelegatedFile() {}

// From src/ThirdParty_Scaleform/0x0041B910_FUN_0041B910.cpp
// FUNCTION: 0x0041B910
void GDelegatedFile::GetFilePath() { pFile->GetFilePath(); }

// From src/ThirdParty_Scaleform/0x0041B940_FUN_0041B940.cpp
// FUNCTION: 0x0041B940
bool GDelegatedFile::vf0C() { return pFile->vf0C(); }

// From src/ThirdParty_Scaleform/0x0041B950_FUN_0041B950.cpp
// FUNCTION: 0x0041B950
int GDelegatedFile::Tell() { return pFile->Tell(); }

// From src/ThirdParty_Scaleform/0x0041B960_FUN_0041B960.cpp
// FUNCTION: 0x0041B960
__int64 GDelegatedFile::LTell() { return pFile->LTell(); }

// From src/ThirdParty_Scaleform/0x0041B970_FUN_0041B970.cpp
// FUNCTION: 0x0041B970
int GDelegatedFile::GetLength() { return pFile->GetLength(); }

// From src/ThirdParty_Scaleform/0x0041B980_FUN_0041B980.cpp
// FUNCTION: 0x0041B980
int GDelegatedFile::GetErrorCode() { return pFile->GetErrorCode(); }

// From src/ThirdParty_Scaleform/0x0041B990_FUN_0041B990.cpp
// FUNCTION: 0x0041B990
int GDelegatedFile::Write(const void* a, int b) { return pFile->Write(a, b); }

// From src/ThirdParty_Scaleform/0x0041B9A0_FUN_0041B9A0.cpp
// FUNCTION: 0x0041B9A0
int GDelegatedFile::Read(void* a, int b) { return pFile->Read(a, b); }

// From src/ThirdParty_Scaleform/0x0041B9B0_FUN_0041B9B0.cpp
// FUNCTION: 0x0041B9B0
int GDelegatedFile::SkipBytes(int a) { return pFile->SkipBytes(a); }

// From src/ThirdParty_Scaleform/0x0041B9C0_FUN_0041B9C0.cpp
// FUNCTION: 0x0041B9C0
int GDelegatedFile::BytesAvailable() { return pFile->BytesAvailable(); }

// From src/ThirdParty_Scaleform/0x0041B9D0_FUN_0041B9D0.cpp
// FUNCTION: 0x0041B9D0
bool GDelegatedFile::Flush() { return pFile->Flush(); }

// From src/ThirdParty_Scaleform/0x0041B9E0_FUN_0041B9E0.cpp
// FUNCTION: 0x0041B9E0
int GDelegatedFile::Seek(int a, int b) { return pFile->Seek(a, b); }

// From src/ThirdParty_Scaleform/0x0041B9F0_FUN_0041B9F0.cpp
// FUNCTION: 0x0041B9F0
__int64 GDelegatedFile::LSeek(__int64 a, int b) {
    __int64 result = pFile->LSeek(a, b);
    _ReadWriteBarrier();
    return result;
}

// From src/ThirdParty_Scaleform/0x0041BA10_FUN_0041BA10.cpp
// FUNCTION: 0x0041BA10
bool GDelegatedFile::ChangeSize(int a) { return pFile->ChangeSize(a); }

// From src/ThirdParty_Scaleform/0x0041BA20_FUN_0041BA20.cpp
// FUNCTION: 0x0041BA20
int GDelegatedFile::CopyFromStream(GFile* a, int b) { return pFile->CopyFromStream(a, b); }

// From src/ThirdParty_Scaleform/0x0041BA30_FUN_0041BA30.cpp
// FUNCTION: 0x0041BA30
bool GDelegatedFile::Close() { return pFile->Close(); }
