from pathlib import Path
import numpy as np,pandas as pd
from sklearn.model_selection import StratifiedKFold,cross_val_predict
from sklearn.metrics import accuracy_score,f1_score,confusion_matrix,classification_report
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.ensemble import RandomForestClassifier,ExtraTreesClassifier,GradientBoostingClassifier,HistGradientBoostingClassifier
from sklearn.svm import SVC
from sklearn.neighbors import KNeighborsClassifier
from sklearn.linear_model import LogisticRegression
from sklearn.discriminant_analysis import LinearDiscriminantAnalysis
from sklearn.neural_network import MLPClassifier
from sklearn.naive_bayes import GaussianNB
import matplotlib.pyplot as plt
import sys
P=Path(__file__).resolve().parent
D=pd.read_csv(sys.argv[1] if len(sys.argv)>1 else P.parent/'data/dataset_bonsai_v2.csv'); D=D[D.sesion=='c25a8a73']; X=[]; Z=[]; y=[]
for _,g in D.groupby('ensayo'):
 a=g.sort_values('tiempo_ms').normalizado.to_numpy(); n=len(a); d=np.diff(a); x=[a.min(),a.max(),a.mean(),a.std(),np.abs(d).mean(),a.argmin()/n,*[v.mean() for v in np.array_split(a,3)]]; X.append(x); Z.append(x+[np.ptp(a),a.argmax()/n,*np.quantile(a,[.1,.25,.5,.75,.9]),np.abs(d).max(),np.sqrt(np.mean(d*d)),*[v.mean() for v in np.array_split(a,10)],*[v.std() for v in np.array_split(a,5)],g.baseline.iloc[0]]); y.append(g.dedo.iloc[0])
X=np.array(X); Z=np.array(Z); y=np.array(y); labels=np.unique(y)
models={'RF 80 (V3 reproduction)':RandomForestClassifier(n_estimators=80,max_depth=6,min_samples_leaf=2,random_state=42,n_jobs=1),'RF 200':RandomForestClassifier(n_estimators=200,min_samples_leaf=2,random_state=42,n_jobs=1),'Extra Trees':ExtraTreesClassifier(n_estimators=200,min_samples_leaf=2,random_state=42,n_jobs=1),'Gradient Boosting':GradientBoostingClassifier(n_estimators=100,max_depth=2,random_state=42),'SVM RBF':make_pipeline(StandardScaler(),SVC(C=3,gamma='scale')),'SVM linear':make_pipeline(StandardScaler(),SVC(kernel='linear',C=1)),'KNN':make_pipeline(StandardScaler(),KNeighborsClassifier(n_neighbors=5,weights='distance')),'Logistic regression':make_pipeline(StandardScaler(),LogisticRegression(max_iter=2000)),'LDA':make_pipeline(StandardScaler(),LinearDiscriminantAnalysis(solver='lsqr',shrinkage='auto')),'Gaussian NB':GaussianNB(),'MLP':make_pipeline(StandardScaler(),MLPClassifier(hidden_layer_sizes=(24,12),max_iter=1500,random_state=42,alpha=.1))}
cv=StratifiedKFold(5,shuffle=True,random_state=42); rows=[]; preds={}
for name,m in models.items():
 for feat,A in [('9 normalized',X),('34 extended incl. baseline',Z),('33 extended no baseline',Z[:,:-1])]:
  p=cross_val_predict(m,A,y,cv=cv); key=(name,feat); preds[key]=p; rows.append(dict(model=name,features=feat,accuracy=accuracy_score(y,p),macro_f1=f1_score(y,p,average='macro'),correct=int((p==y).sum())) )
R=pd.DataFrame(rows).sort_values(['accuracy','macro_f1'],ascending=False); R.to_csv(P/'comparison.csv',index=False); print(R.to_string(index=False)); best=R.iloc[0]; p=preds[(best.model,best.features)]; print(confusion_matrix(y,p,labels=labels)); print(classification_report(y,p)); pd.DataFrame(confusion_matrix(y,p,labels=labels),index=labels,columns=labels).to_csv(P/'best_confusion.csv'); pd.DataFrame(classification_report(y,p,output_dict=True)).T.to_csv(P/'best_metrics.csv'); fig,ax=plt.subplots(figsize=(8,6)); t=R.groupby('model').accuracy.max().sort_values(); ax.barh(t.index,t*100); ax.set(xlim=(0,100),xlabel='Best exploratory cross-validation accuracy (%)'); ax.axvline(25,ls='--'); fig.tight_layout(); fig.savefig(P/'comparison.png',dpi=300)
