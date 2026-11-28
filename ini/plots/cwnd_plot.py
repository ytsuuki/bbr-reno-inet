import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
import sys
# Usage: python3 cwnd_plot.py <results dir under ini/> <output.png> "<title suffix>"
#   needs <results>/BDP1_BBR-#0, BDP4_BBR-#0, BBR_SINGLE-#0 (.sca/.vec) and ini/results_before_fix/BBR_SINGLE-#0.vec
RES=sys.argv[1]; OUT=sys.argv[2]; LABEL=sys.argv[3]
import os
R=os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))  # the ini/ directory
MSS=1460
BLUE='#2a78d6'; ORANGE='#eb6834'; SURF='#fcfcfb'; T1='#0b0b0b'; T2='#52514e'; GRID='#e4e3df'
def load(vec, wanted):
    ids={}
    for l in open(vec):
        if l.startswith('vector '):
            p=l.split()
            for key,(mod,name) in wanted.items():
                if p[2].startswith(mod) and p[3].split(':')[0]==name: ids[p[1]]=key
    d={k:([],[]) for k in wanted}
    for l in open(vec):
        p=l.split()
        if len(p)==4 and p[0] in ids:
            d[ids[p[0]]][0].append(float(p[2])); d[ids[p[0]]][1].append(float(p[3])/MSS)
    return d
W={'BBR':('BbrDumbbell.clientB.tcp.conn','cwnd'),'Reno':('BbrDumbbell.clientR.tcp.conn','cwnd')}
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':10,'axes.edgecolor':GRID,'axes.labelcolor':T2,
    'xtick.color':T2,'ytick.color':T2,'axes.facecolor':SURF,'figure.facecolor':SURF})
fig,axs=plt.subplots(3,1,figsize=(11,11),gridspec_kw={'height_ratios':[1,1,0.9]})
def style(ax,title,ylabel):
    ax.set_title(title,loc='left',color=T1,fontsize=11.5,fontweight='bold',pad=10)
    ax.set_ylabel(ylabel); ax.grid(axis='y',color=GRID,lw=0.8); ax.set_axisbelow(True)
    for s in ('top','right'): ax.spines[s].set_visible(False)
def shares(cfg):
    rx={}
    for l in open(f'{R}/{RES}/{cfg}-#0.sca'):
        if l.startswith('scalar ') and ' bytesRcvd ' in l: p=l.split(); rx[p[1].split('.')[1]]=float(p[3])
    t=rx['serverB']+rx['serverR']; return 100*rx['serverB']/t, 100*rx['serverR']/t
for ax,cfg,label in [(axs[0],'BDP1_BBR','(a) 1 BDP buffer (34 packets)'),(axs[1],'BDP4_BBR','(b) 4 BDP buffer (134 packets)')]:
    b,r=shares(cfg); title=f'{label} — BBR {b:.1f}% / Reno {r:.1f}% of bytes delivered'
    d=load(f'{R}/{RES}/{cfg}-#0.vec',W)
    for k,c in (('Reno',ORANGE),('BBR',BLUE)):
        ax.step(d[k][0],d[k][1],where='post',color=c,lw=1.2,label=k)
    ax.axhline(34,color=T2,lw=0.8,ls=(0,(4,3)))
    ax.text(1,34,'BDP = 34 pkts',va='center',ha='left',color=T2,fontsize=9,bbox=dict(fc=SURF,ec='none',pad=1.5))
    style(ax,title,'cwnd (packets of 1460 B)'); ax.set_xlim(0,max(d['BBR'][0])); ax.set_ylim(bottom=0)
    ax.legend(loc='lower right',bbox_to_anchor=(1,1.0),frameon=False,ncol=2,labelcolor=T1)
    ax.set_xlabel('simulation time (s)')
# (c) ProbeRTT close-up, BBR alone, before vs after the m_minPipeCwnd fix
Wb={'BBR':('BbrDumbbell.clientB.tcp.conn','cwnd')}
before=load(f'{R}/results_before_fix/BBR_SINGLE-#0.vec',Wb)['BBR']; after=load(f'{R}/{RES}/BBR_SINGLE-#0.vec',Wb)['BBR']
ax=axs[2]; lo,hi=10.35,10.85
def win(s): return [t for t in s[0] if lo<=t<=hi],[v for t,v in zip(*s) if lo<=t<=hi]
tb,vb=win(before); ta,va=win(after)
ax.step(tb,vb,where='post',color=ORANGE,lw=1.6,label='before fix (min cwnd 1 packet)')
ax.step(ta,va,where='post',color=BLUE,lw=1.6,label='after fix (min cwnd 4 packets)')
ax.annotate('1 packet',xy=(10.6,1),xytext=(10.66,14),color=T1,fontsize=9,arrowprops=dict(arrowstyle='-',color=T2,lw=0.8))
ax.annotate('4 packets',xy=(10.55,4),xytext=(10.44,20),color=T1,fontsize=9,arrowprops=dict(arrowstyle='-',color=T2,lw=0.8))
style(ax,'(c) One BBR ProbeRTT episode, BBR alone — what the m_minPipeCwnd fix changes','cwnd (packets of 1460 B)')
ax.set_xlim(lo,hi); ax.set_ylim(0,80); ax.set_xlabel('simulation time (s)')
ax.legend(loc='center',bbox_to_anchor=(0.6,0.55),frameon=False,labelcolor=T1)
fig.suptitle(f'Congestion window over time, 10 Mbps / 40 ms dumbbell — {LABEL}',x=0.06,ha='left',color=T1,fontsize=13,fontweight='bold')
fig.tight_layout(rect=(0,0,1,0.97))
out=f'{R}/plots/{OUT}'; fig.savefig(out,dpi=130); print(out)
