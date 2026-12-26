# Independent brute force max S2/D2 for N<=20 via combinations, descending size.
import itertools
from collections import Counter
def ok(A,mode):
 if mode==0: vals=[A[i]+A[j] for i in range(len(A)) for j in range(i,len(A))]
 else: vals=[A[j]-A[i] for i in range(len(A)) for j in range(i+1,len(A))]
 return max(Counter(vals).values(),default=0)<=2
def mx(N,mode):
 for k in range(N,0,-1):
  for A in itertools.combinations(range(1,N+1),k):
   if ok(A,mode): return k
 return 0
# expected from exact C table (filled in README/data.csv); spot values:
EXP={(0,10):6,(0,15):8,(0,18):9,(1,10):6,(1,15):7,(1,18):7}
for mode in (0,1):
 for N in range(1,19):
  v=mx(N,mode); print(mode,N,v)
  if (mode,N) in EXP: assert v==EXP[(mode,N)],(mode,N,v)
assert ok((1,2,3,4,6,8,12,17,20),0); assert not ok((1,2,3,4,5),0); assert not ok((1,2,3,4),1)
print("PASS")
