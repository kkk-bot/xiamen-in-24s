from layout import cut
import numpy as np,wave
R=48000;g=np.random.default_rng(98)
def t(d):return np.arange(round(d*R))/R
def noise(x,k):
 u=np.cumsum(g.normal(size=len(x)+k));return (u[k:]-u[:-k])/np.sqrt(k)
a=np.zeros((R*28,2));pi=np.pi
def add(s,v,p=0):
 i=round(s*R);j=min(len(v),len(a)-i)
 a[i:i+j]+=v[:j,None]*[1-p,1+p]
def hz(n):return 440*2**((n-69)/12)
def strings(s,n,amp,p=0,bell=False):
 x=t(2.45);f=hz(n)
 phase=2*pi*f*(x-.0003*np.exp(-x*95)+.000083*np.sin(x*31))
 if bell:v=sum(np.sin(r*phase)*u*np.exp(-x*e) for r,u,e in [(1,1,2.8),(2.001,.38,2),(2.76,.18,6),(4.11,.16,5),(5.3,.08,7)])
 else:
  v=sum(np.sin((k+.00027*k*k)*phase+.18*k)*np.exp(-x*(1.98+.74*k))*np.sin(.78*k)/k**.75 for k in range(1,12))
  v+=.086*noise(x,8)*np.exp(-x*57)
 v*=np.minimum(1,x*370)*amp
 for d,m,pos in [(0,1,p),(.139,.115,-.54),(.235,.095,.54),(.371,.057,-p)]:add(s+d,v*m,pos)
def drum(s,amp,high=False):
 x=t(.9);f=154 if high else 71
 phase=2*pi*(f*x-1.8*np.exp(-x*56))
 v=(np.sin(phase)+.45*np.sin(phase*1.58)+.23*np.sin(phase*1.97))*np.exp(-x*(20 if high else 10))
 v+=noise(x,11)*.42*np.exp(-x*60)+noise(x,2)*.2*np.exp(-x*160)
 if not high:v+=.52*np.sin(2*pi*41*x)*np.exp(-x*6)
 v*=np.minimum(1,x*850)
 add(s,amp*v);add(s+.084,amp*v*.08,-.36)
def gong(s,amp):
 x=t(2.5);v=0
 for k in [1,1.424,1.96,2.28,2.75,3.38,4.06,5.55,6.37,7.9,9.1]:
  v+=np.sin(2*pi*(292*k*x+1.3*k*np.exp(-x*17)))*np.exp(-x*(1.85+k*.35))/k**.44
 add(s,v*amp*np.minimum(1,x*120),-.16)
def wind(s,d,amp):
 x=t(d+.45);v=(noise(x,27)+noise(x,144)*.65)*amp*np.exp(-abs(x-d)*4/d)
 add(s-d,v,.27);add(s-d+.019,v*.47,-.46)
def sheng(s,d,n,amp,p):
 x=t(d);phase=2*pi*hz(n)*(x+.000064*np.sin(32*x)-.0004*np.exp(-x*18))
 v=sum(np.sin(k*phase+.4)*(.72**k)/k**.44 for k in range(1,10))
 add(s,v*amp*np.minimum(1,x*6)*np.minimum(1,(d-x)*6)*(.92+.08*np.sin(29*x)),p)
beat=lambda b:55/24+(b-4)*.51666
for i,n in zip([0,1,1.33,2,4,6,8],[57,64,61,52,54,47,56]):strings(beat(i),n,.244 if i<4 else .21,.12*(-1)**int(i))
for i in [0,1,3,5,7,9]:drum(beat(i),.066,True)
for f,n in [(55,78),(80,71),(105,68)]:strings(f/24,n,.18,.05,True)
for f in cut[1:-1]:
 s=(378 if f==376 else f)/24
 drum(s,.29 if f in [55,130,179,204,279,328,376,413,424,477] else .175 if f<424 else .16, f in [167,191,216,241,266,316,353,390,435,445,456,466])
for f in [130,204,279,376,413,477]:gong((378 if f==376 else f)/24,.071 if f!=477 else .11)
for f in [55,105,155,204,241,279,328,365,401,424,466]:wind(f/24,.38,.038)
for i,n in enumerate([64,68,71,73,76,71,68,66,64,61,59,61,64,66,68,71,73,76,78,76,73,71,68,66,64,68,71,76]):
 s=beat(10+i*.75)
 if s<15.42:strings(s,n,.134 if i%2==0 else .109,.17*(-1)**i)
for i,n in enumerate([64,66,68,71,73,76,78,80,83,85,88,90,92,95,97,100]):
 strings(15.99+i*.231,n,.11,-.2+i*.024)
for i in range(45):
 s=beat(10+i*.5)
 if s<15.35 or 15.93<s<17.63:drum(s,.054+i*.001,True)
for i,n in enumerate([52,59,64,68,71,76]):
 sheng(5.35+i*.33,14.68-i*.33,n,.067 if i<4 else .026,.36*(-1)**i)
for i,n in enumerate([71,73,76,78,80,83,85,88]):
 sheng(15.8+.47*i,.67,n,.12,.15*(-1)**i)
x=t(20)
add(0,.16*np.sin(2*pi*hz(28)*x)*np.interp(x,[0,2,5,13,18,20],[0,.09,.32,.55,1,1])*(.8+.2*np.sin(12.16*x)))
for p in [-.58,.58]:add(0,(noise(x,81)*.014+noise(x,17)*.004)*np.exp(-x*.58),p)
# light porcelain rattles
for i in range(21):
 x=t(.16);s=11.731+g.random()*.675
 add(s,(np.sin(2*pi*g.uniform(1600,2900)*x)+noise(x,2))*.068*np.exp(-x*84),g.uniform(-.43,.43))
for i in range(96):
 x=t(.1);add(17.21+g.random()*.39,noise(x,6)*.051*np.exp(-x*77),g.uniform(-.67,.67))
x=t(24)
a[:len(x)]*=np.interp(x,[0,15.42,15.5,15.73,15.75,19.872,19.875,19.92,20.22,24],[1,1,.07,.07,1,1,1,.66,0,0])[:,None]
q=t(3.8)
for p in [-.52,.52]:add(20,(noise(q,76)*.008+noise(q,9)*.002)*np.sin(q*.825),p)
add(21.215,(np.sin(2*pi*hz(40)*q)+.25*np.sin(2*pi*hz(52)*q))*.225*np.minimum(1,q*6)*np.exp(-q*1.45))
a=np.tanh(a[:len(x)]*1.49)*np.clip((24-x)*1.62,0,1)[:,None]
with wave.open('island.wav','w') as f:
 f.setparams((2,2,R,0,'NONE',''));f.writeframes((a*29100).astype('<i2').tobytes())
