from pathlib import Path
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT=Path(__file__).resolve().parent
RESULTS=ROOT/"results"; G=ROOT/"graphs"; G.mkdir(exist_ok=True)
plt.rcParams.update({"figure.dpi":150,"font.size":11,"axes.spines.top":False,"axes.spines.right":False,
                     "axes.grid":True,"grid.alpha":0.22,"axes.axisbelow":True,"legend.frameon":False,
                     "lines.linewidth":2.1,"lines.markersize":5.5})
df=pd.read_csv(RESULTS/"benchmark.csv")
assert len(df)==40, f"Expected 40 archived rows, found {len(df)}"
rows=[]
for method in ("critical","reduction"):
    med=df.groupby("p")[method+"_time"].median()
    baseline=float(med.loc[1])
    for p,t in med.items(): rows.append({"method":method,"p":int(p),"time_seconds":float(t),"speedup":baseline/float(t),"efficiency":baseline/float(t)/int(p)})
a=pd.DataFrame(rows);a.to_csv(RESULTS/"summary.csv",index=False)
labels={"critical":"Critical section","reduction":"OpenMP reduction"}
for col,title,ylabel,file in [("speedup","OpenMP trapezoidal integration: 1,000,000 intervals","Speedup","speedup.png"),
                              ("time_seconds","OpenMP integration: execution time","Median runtime (ms)","runtime.png"),
                              ("efficiency","OpenMP integration: parallel efficiency","Efficiency","efficiency.png")]:
    fig,ax=plt.subplots(figsize=(8,4.8),layout="constrained")
    for method,g in a.groupby("method",sort=True):
        g=g.sort_values("p"); y=g[col]*1000 if col=="time_seconds" else g[col]
        ax.plot(g.p,y,"o-",label=labels[method])
    if col=="speedup":
        ps=[1,2,3,4];ax.plot(ps,ps,"--",color="0.5",label="Ideal")
    ax.set(title=title,xlabel="Threads",ylabel=ylabel);ax.set_xticks([1,2,3,4]);ax.legend(fontsize=9)
    fig.savefig(G/file,dpi=180);plt.close(fig)
print("Regenerated OpenMP summary and plots.")
