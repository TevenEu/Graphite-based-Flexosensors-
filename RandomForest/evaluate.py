from pathlib import Path
import numpy as np,pandas as pd,matplotlib.pyplot as plt
from sklearn.ensemble import RandomForestClassifier
from sklearn.model_selection import StratifiedKFold,cross_val_predict
from sklearn.metrics import classification_report,confusion_matrix
P=Path(__file__).resolve().parent
D=pd.read_csv(P/'data/dataset_bonsai_v2.csv'); D=D[D.sesion=='c25a8a73']; X=[];y=[]
for _,g in D.groupby('ensayo'):
 a=g.sort_values('tiempo_ms').normalizado.to_numpy(); n=len(a); X.append([a.min(),a.max(),a.mean(),a.std(),np.abs(np.diff(a)).mean(),a.argmin()/n,*[v.mean() for v in np.array_split(a,3)]]); y.append(g.dedo.iloc[0])
X=np.array(X); y=np.array(y); labels=np.unique(y)
# Independent reproduction using the V3 feature family; not the original training script.
rf=RandomForestClassifier(n_estimators=80,max_depth=6,min_samples_leaf=2,random_state=42,n_jobs=1)
p=cross_val_predict(rf,X,y,cv=StratifiedKFold(5,shuffle=True,random_state=42)); m=confusion_matrix(y,p,labels=labels); r=classification_report(y,p,output_dict=True); print(m,r['accuracy'],r['macro avg']); pd.DataFrame(r).T.to_csv(P/'results/metrics.csv');pd.DataFrame(m,index=labels,columns=labels).to_csv(P/'results/confusion.csv')
fig,ax=plt.subplots(figsize=(5,4)); ax.imshow(m,cmap='Greys',vmin=0,vmax=30); names=['Ring','Index','Middle','Little']; ax.set(xticks=range(4),yticks=range(4),xticklabels=names,yticklabels=names,xlabel='Predicted finger',ylabel='Actual finger');
for i in range(4):
 for j in range(4): ax.text(j,i,str(m[i,j]),ha='center',va='center',color='white' if m[i,j]>16 else 'black')
fig.tight_layout();fig.savefig(P/'results/bonsai_confusion.png',dpi=300);plt.close(fig)
# Signal examples are actual first trial in each class.
fig,ax=plt.subplots(figsize=(6,3.5));
for label,name in zip(labels,names):
 g=D[D.dedo==label];g=g[g.ensayo==g.ensayo.iloc[0]];ax.plot(g.tiempo_ms/1000,g.normalizado,label=name)
ax.set(xlabel='Time (s)',ylabel='Relative ADC change');ax.legend();fig.tight_layout();fig.savefig(P/'results/bonsai_signals.png',dpi=300)
