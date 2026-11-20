struct Source { unsigned first; unsigned second; };
struct Record { unsigned first; unsigned second; unsigned third; unsigned fourth; };
struct FUN_00938840_Class {
    Record* records;
    int FUN_009358D0(Source**, unsigned);
    void FUN_00937190(Source**, unsigned);
    void FUN_00938840(Source**);
};

// Adds or forwards a source record.
// FUNCTION: 0x00938840
void FUN_00938840_Class::FUN_00938840(Source** source)
{
    Source* value = *source;
    unsigned key = value->first;
    Record* records = this->records;
    if (records) {
        int index = this->FUN_009358D0(source, records[0].second & key);
        if (index >= 0) {
            Record* record = (Record*)((char*)records + index * 16 + 12);
            record->first = value->first;
            Source* other = (Source*)source[1];
            record->second = other->first;
            record->third = other->second;
            return;
        }
    }
    this->FUN_00937190(source, key);
}
