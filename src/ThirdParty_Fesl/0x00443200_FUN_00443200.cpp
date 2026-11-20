struct FUN_00443200 {
    __int64 GetValue() const;
};

// FUNCTION: 0x00443200
__int64 FUN_00443200::GetValue() const
{
    return *reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0xb8);
}
