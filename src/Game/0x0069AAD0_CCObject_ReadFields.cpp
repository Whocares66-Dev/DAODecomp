#include "VC8VectorAccess.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "EventListener.h"
#include "ScriptVariableTable.h"
#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include <map>
#include <string>
#include <set>
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
template<> void set<int>::_Mybase::const_iterator::_Dec();
template<> set<int>::iterator set<int>::_Mybase::insert(set<int>::iterator, const int&);
}
#include "Quaternion.h"
#include "ResRef.h"
#include <new>
#include <vector>
#include "SEffectsHolder.h"
#include "CGameObject.h"
#include "LocString.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" void __cdecl _invalid_parameter_noinfo();


#include "TlkString.h"


__forceinline void PushEventListener(std::vector<unsigned int>& listeners, const unsigned int& value, EventListener* listener) { if(listeners.size()<listeners.capacity()) VC8VectorLast(listeners)=std::vector<unsigned int>::Fill(VC8VectorLast(listeners),(unsigned int)listener); else listeners.insert(std::vector<unsigned int>::iterator(VC8VectorLast(listeners),&listeners),value); }
__forceinline void ReadAndPushEventListener(std::vector<unsigned int>& listeners, EventListener* listener, const unsigned int& value, CResGFF* gff, unsigned* item) { listener->ReadFromGff3(gff,item); PushEventListener(listeners,value,listener); }
// FUNCTION: 0x0069AAD0
int CCObject::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int flags)
{
 int success; int result; __declspec(align(16)) Math::Vector4f pos; pos.x=0.0f; pos.y=0.0f; pos.z=0.0f;
 float x=roomId.x; pos.x=gff->ReadFieldFLOAT(handle,"XPosition",&success,x); result=success & 1;
 float y=roomId.y; pos.y=gff->ReadFieldFLOAT(handle,"YPosition",&success,y); result &= success;
 float z=roomId.z; pos.z=gff->ReadFieldFLOAT(handle,"ZPosition",&success,z); result &= success; SetPosition(&pos,false);
 placementRotation.x=gff->ReadFieldFLOAT(handle,"XOrientation",&success,0.0f); result &= success;
 placementRotation.y=gff->ReadFieldFLOAT(handle,"YOrientation",&success,0.0f); result &= success;
 placementRotation.z=gff->ReadFieldFLOAT(handle,"ZOrientation",&success,0.0f); result &= success;
 placementRotation.w=gff->ReadFieldFLOAT(handle,"WOrientation",&success,1.0f); result &= success;
 { __declspec(align(16)) Math::Vector4f axis; SetOrientation((__m128*)placementRotation.GetYAxis((Vector3*)&axis)); }
 ForScript_SetLocName(gff->ReadFieldCExoLocString(handle,"LocName",&success,nameAttribute.GetAddress_0xC())); result &= success;
 ECBase::ECString tag=gff->ReadFieldCExoString(handle,"Tag",&success,tagText); if(tag.size()) tagText=tag;
 int a=gff->ReadFieldINT(handle,"Active",&success,0); if(success) active=a!=0;
 ResRef temp=gff->ReadFieldCResRef(handle,"TemplateResRef",&success,CResRef("")); if(success) temp.ToString(&templateName);
 ResRef event=gff->ReadFieldCResRef(handle,"EventScript",&success,CResRef("")); if(success && ((CResRef*)&event)->GetLength()) { ECBase::ECString s; event.ToString(&s); eventScriptName=s; objectTimer=0; }
 destroyable=gff->ReadFieldBYTE(handle,"IsDestroyable",&success,destroyable)!=0; plot=gff->ReadFieldBYTE(handle,"Plot",&success,plot)!=0; immortal=gff->ReadFieldBYTE(handle,"Immortal",&success,(unsigned char)immortal);
 unsigned es, item; struct { unsigned handle; char label[16]; } list; gff->GetStruct(&es,handle,"EventScripts"); gff->GetList(&list,&es,"EnabledEvents");
 int i=0; while(i<gff->GetListCount(&list)) { gff->GetListElement(&item,&list,i); int id=gff->ReadFieldINT(&item,"EventId",&success,0); std::set<int>::iterator it=destroyable.end(); it._Dec(); destroyable.insert(it,id); ++i; }
 gff->GetList(&list,&es,"EventListeners"); for(i=0;i<gff->GetListCount(&list);++i) { gff->GetListElement(&item,&list,i); EventListener* listener=new EventListener; ReadAndPushEventListener(previousCommand,listener,(unsigned int)listener,gff,&item); }
 lastHostileActor=gff->ReadFieldDWORD(handle,"LastHostileActor",&success,lastHostileActor); reactionOverrideSet=gff->ReadFieldBYTE(handle,"GroupOverridden",&success,(unsigned char)reactionOverrideSet); reactionOverrideValue=gff->ReadFieldBYTE(handle,"GroupForceHsti",&success,(unsigned char)reactionOverrideValue); groupId=gff->ReadFieldDWORD(handle,"GroupId",&success,groupId); teamId=gff->ReadFieldINT(handle,"TeamId",&success,teamId); field3c8=teamId; _ReadWriteBarrier();
 int level=scriptVariables; level=gff->ReadFieldINT(handle,"AILevel",&success,level); if(success) { SetAILevel(level); aiLevelLock=1; } interactionRadius=gff->ReadFieldFLOAT(handle,"InteractRadius",&success,interactionRadius);
 int effect[3]={0,0,0}; static_cast<SEffectsHolder*>(this)->ReadFromSave(gff,handle,effect); scriptVariables.ReadFromGff3(gff,handle,1,(flags&1)!=1); resRef.CopyLowered(gff->ReadFieldCResRef(handle,"Conversation",&success,resRef)); return result;
}




