"""Which data items the address library names function-local (Scope::Func::s_x) sit inside their object's plain .data/.bss run in GOG.

VC8 puts every function-local static in its own COMDAT section (any flags), which the linker places after the object's
plain data; an item whose exe neighbours on both sides are plain globals/class statics of the same object therefore cannot
be function-local in the original. Reads build/link/data/items.json (tools/link/data_compare.py); writes build/f1_rows.json.
"""
import json,collections,re,sys
d=json.load(open("build/link/data/items.json"))
LOCAL=re.compile(r"@\?\w*@?\?\?")
def islocal(x): return bool(LOCAL.search(x["name"]))
items=[x for x in d if x["section"] in(".data",".bss") and x.get("address") and x["category"] in("initialized global/static","global/static (bss)","static guard (bss)")]
for x in items: x["a"]=int(x["address"],16)
items.sort(key=lambda x:(x["section"],x["a"]))
rows=[]
n=len(items)
for sec in (".data",".bss"):
    S=[x for x in items if x["section"]==sec]
    i=0
    while i<len(S):
        if islocal(S[i]) and S[i]["category"]!="static guard (bss)":
            j=i
            while j+1<len(S) and islocal(S[j+1]) and S[j+1]["obj"]==S[i]["obj"]: j+=1
            prev=S[i-1] if i>0 else None; nxt=S[j+1] if j+1<len(S) else None
            ob=S[i]["obj"]
            if prev and nxt and prev["obj"]==ob and nxt["obj"]==ob and not islocal(prev) and not islocal(nxt):
                for k in range(i,j+1):
                    L=S[k]; rows.append(dict(a=L["a"],name=L["name"],obj=ob,sec=sec,size=L["size"],prev=prev["name"],pa=prev["a"],next=nxt["name"],na=nxt["a"],status=L["status"],run=(S[i]["a"],S[j]["a"])))
            i=j+1
        else: i+=1
json.dump(rows,open("build/f1_rows.json","w"),indent=0)
c=collections.Counter(r["obj"] for r in rows)
print(len(rows)); 
for o,k in c.most_common(): print(k,o)
