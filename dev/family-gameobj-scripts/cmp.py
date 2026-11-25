import json,sys
a=json.load(open(sys.argv[1]));b=json.load(open(sys.argv[2]))
bad=0
for f in b:
    x=a.get(f);y=b[f]
    if x!=y:
        full=lambda v:v!='ERR' and v[0]==v[1]
        flag='WORSE' if (full(x) and not full(y)) or (x!='ERR' and y!='ERR' and y[0]<x[0]) else 'diff'
        if flag=='WORSE': bad+=1
        print(flag,f,x,y)
print('worse',bad)
