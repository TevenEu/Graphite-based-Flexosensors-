import numpy as np,pandas as pd, pathlib, struct
from sklearn.ensemble import RandomForestClassifier,ExtraTreesClassifier
from sklearn.neural_network import MLPClassifier
from sklearn.preprocessing import StandardScaler
from sklearn.pipeline import make_pipeline
from sklearn.model_selection import StratifiedKFold,cross_val_predict
from sklearn.metrics import accuracy_score,confusion_matrix
P=pathlib.Path(__file__).parent
N=297

def features(a):
 d=np.diff(a); chunks=np.split(a, 3); m=a.mean(); lo=a.min(); hi=a.max()
 return [lo,hi,m,a.std(),np.abs(d).mean(),a.argmin()/N,*[c.mean() for c in chunks],hi-lo,np.abs(a).mean(),np.sqrt(np.mean(a*a)),a.argmax()/N,d.min(),d.max(),a[0:33].mean(),a[-33:].mean(),np.mean(a<0),np.mean(a>0),np.abs(d).max()]

def load():
 p=P.parents[1]/'data/dataset_bonsai_v2.csv'; df=pd.read_csv(p); df=df[df.sesion=='c25a8a73']; X=[];y=[]
 for _,g in df.groupby('ensayo'):
  a=g.normalizado.to_numpy()[:N]; assert len(a)==N; X.append(features(a)); y.append(g.dedo.iloc[0])
 return np.array(X),np.array(y)
X,y=load(); classes=np.unique(y); cv=StratifiedKFold(5,shuffle=True,random_state=42)
rf=RandomForestClassifier(n_estimators=64,max_depth=6,min_samples_leaf=2,random_state=42,n_jobs=1)
mlp=make_pipeline(StandardScaler(),MLPClassifier(hidden_layer_sizes=(24,12),alpha=.1,max_iter=700,random_state=42,early_stopping=False))
# Fixed configurations; fold-wise normalization for MLP.
pr=cross_val_predict(rf,X,y,cv=cv,method='predict_proba'); pn=cross_val_predict(mlp,X,y,cv=cv,method='predict_proba'); ph=(pr+pn)/2
for name,p in [('RF',pr),('MLP',pn),('Hybrid',ph)]:
 print(name,accuracy_score(y,classes[p.argmax(1)]));print(confusion_matrix(y,classes[p.argmax(1)]))
rf.fit(X,y);mlp.fit(X,y)
# Export compact 7-byte nodes, quantized leaf scores.
nodes=[]; roots=[]
for est in rf.estimators_:
 t=est.tree_; off=len(nodes); roots.append(off)
 for i,f in enumerate(t.feature):
  if f<0:
   v=t.value[i,0]; q=np.rint(v/v.sum()*255).astype(int); payload=sum(int(k)<<(8*j) for j,k in enumerate(q)); nodes.append((255,0,payload))
  else: nodes.append((int(f),off+int(t.children_right[i]),struct.unpack('<I',struct.pack('<f',t.threshold[i]))[0]))
print('Nodes',len(nodes),'bytes',len(nodes)*7+len(roots)*2)
sc,net=mlp.steps[0][1],mlp.steps[1][1]
# Evaluate quantized final model on training data as export consistency only.
def quant(w):
 s=max(np.abs(w).max()/127,1e-9); return np.rint(w/s).astype(np.int8),s
z=sc.transform(X)
for i,(w,b) in enumerate(zip(net.coefs_,net.intercepts_)):
 q,s=quant(w); z=z@(q.astype(float)*s)+b; z=np.maximum(z,0) if i<2 else z
z=np.exp(z-z.max(1,keepdims=True)); z/=z.sum(1,keepdims=True)
print('Quantized MLP training agreement',np.mean(z.argmax(1)==net.predict(sc.transform(X)).astype(str).searchsorted(classes) if False else z.argmax(1)==net.predict_proba(sc.transform(X)).argmax(1)))
def floats(a): return ','.join(f'{float(v):.9e}f' for v in np.ravel(a))
src=['#include <Arduino.h>','#include <avr/pgmspace.h>','#include <math.h>','#include <string.h>','struct __attribute__((packed)) Node { uint8_t f; uint16_t right; uint32_t payload; };','const Node forest[] PROGMEM={']
src+=['{%d,%d,0x%08XUL},'%n for n in nodes];src+=['};','const uint16_t roots[] PROGMEM={'+','.join(map(str,roots))+'};']
src+=['const float center[] PROGMEM={'+floats(sc.mean_)+'};','const float invscale[] PROGMEM={'+floats(1/sc.scale_)+'};']
for i,(w,b) in enumerate(zip(net.coefs_,net.intercepts_)):
 q,s=quant(w);src+= [f'const int8_t w{i}[] PROGMEM={{'+','.join(map(str,q.ravel()))+'};',f'const float b{i}[] PROGMEM={{'+floats(b)+'};',f'const float s{i}={s:.9e}f;']
(P/'model_generated.txt').write_text('\n'.join(src)+'\n')
