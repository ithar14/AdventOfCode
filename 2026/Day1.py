from time import time

puzzle_input = """57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76"""

vals= puzzle_input.split("\n")

def slow_sol(vals, reverse=True):
    ids={}
    for v in vals:
        ids.update({v:vals.count(v)})
    ids=sorted(ids, reverse=reverse, key=lambda k : ids[k])
    mult=1
    for i in ids[:3]: 
        mult*=int(i)
    return mult

def fast_sol(vals, reverse=True):
    ids={}
    for v in vals:
        ids[v]=ids.get(v,0)+1
    ids=sorted(ids, reverse=reverse, key=lambda k : ids[k])
    mult=1
    for i in ids[:3]: 
        mult*=int(i)
    print(mult)
    return mult

print("... part1 ...")    
t1= time()
mult= fast_sol(vals, reverse=True)
t2=time()
print("%.2f s"%(t2-t1))

print("... part2 ...")    
t1= time()
mult= fast_sol(vals, reverse=False)
t2=time()
print("%.2f s"%(t2-t1))