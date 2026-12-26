# Validate every witness in data.csv directly; negative controls.
import csv
from collections import Counter
def ok(A,mode):
 vals=[A[i]+A[j] for i in range(len(A)) for j in range(i,len(A))] if mode=='sum' else [A[j]-A[i] for i in range(len(A)) for j in range(i+1,len(A))]
 return max(Counter(vals).values(),default=0)<=2
n=0
for r in csv.DictReader(open('data.csv')):
 A=[int(x) for x in r['witness'].split(';')]
 assert len(A)==int(r['size']) and A==sorted(set(A)) and 1<=A[0] and A[-1]<=int(r['N'])
 assert ok(A,r['mode']),(r,A); n+=1
assert not ok([1,2,3,4,5],'sum'); assert not ok([1,2,3,4],'diff')
print('PASS witnesses',n)
