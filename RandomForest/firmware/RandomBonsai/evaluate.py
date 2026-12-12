import pandas as pd,numpy as np
from sklearn.ensemble import RandomForestClassifier
from sklearn.model_selection import StratifiedKFold,cross_val_predict
from sklearn.metrics import confusion_matrix,accuracy_score
x=pd.read_csv(__import__('pathlib').Path(__file__).resolve().parents[2]/'data/dataset_bonsai.csv'); rows=[]
for (d,e),g in x.groupby(['dedo','ensayo']):
 a=g.adc.to_numpy(); delta=np.diff(a); rows.append([d,e,int(a.min()),int(a.max()),int(a.max()-a.min()),int(a.sum()//len(a)),int(np.abs(delta).sum()),int(np.abs(delta).max())])
f=pd.DataFrame(rows,columns=['dedo','ensayo','min','max','range','mean','variation','maxstep']); print(f.groupby('dedo').mean(numeric_only=True)); X=f.iloc[:,2:].to_numpy(); y=f.dedo.to_numpy(); m=RandomForestClassifier(n_estimators=5,max_depth=3,min_samples_leaf=2,random_state=42); p=cross_val_predict(m,X,y,cv=StratifiedKFold(5,shuffle=True,random_state=42));print(accuracy_score(y,p));print(m.fit(X,y).classes_);print(confusion_matrix(y,p,labels=m.classes_));print('nodes',sum(t.tree_.node_count for t in m.estimators_)); print(f.to_string(index=False))
