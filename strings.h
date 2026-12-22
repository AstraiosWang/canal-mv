// Counterpoint. A resonating string is fixed between two independent bridges.
// A trace exists only during a note's journey and its ring-down.
struct LineNote{char kind;F start,w,d;int p,lead;};
#include "lattice.h"
void duet(){
 static const auto music=[](){
 vector<LineNote> a;ifstream f("data/strings.dat");LineNote e;
 while(f>>e.kind>>e.start>>e.w>>e.d>>e.p>>e.lead)if(e.kind!='B')a.push_back(e);
 if(a.size()<180)throw runtime_error("missing voicing");
 // The chord transcription stops on the first accent of the closing fill.
 // Retain the final single-note cues from the full melodic track.
 for(auto &m:score.tr['C'].a)if(m.t>206.2f&&m.t<208.f&&m.p>=50&&m.p<=78)
    a.push_back({'C',m.t,m.w,m.d,int(m.p),1});
 return a;}();
 F s=t-178.616f;
 F enter=ramp(178.13f,179.86f),expand=ramp(178.48f,180.63f);
 F flip=ramp(191.26f,194.36f);
 F gather=interval(189.23f,191.68f,192.61f,195.08f);
 F wideOpen=interval(180.23f,182.44f,183.93f,186.87f);
 F coda=interval(195.86f,198.56f,202.64f,205.57f);
 F end=ramp(204.81f,208.76f),shut=ramp(206.55f,210.69f);
 F pale=interval(184.85f,187.62f,188.33f,190.79f);
 F ka=stroke('K',.119f),sn=stroke('N',.061f),hi=stroke('H',.047f);
 light=.002f+.178f*pale;exposure=.84f;bloom=1.09f+.27f*coda;
 lamp={-4.01f+7.21f*flip,6.9f,3.38f};fog=.65f;wide=22;doff=5.71f;
 // Long lens arc around the instrument. Knots follow call, pickup,
 // short run, suspended chord, exchange of roles and the closing cadence.
 struct View{F t,a,b,d,r,x,y,z;};
 static const View shots[]={
 {177.4f,.18f,.13f,15.65f,.06f,0,0,0},
 {179.86f,-.12f,.075f,15.56f,.011f,0,.11f,0},
 {181.23f,-.65f,.29f,12.09f,-.12f,-1.66f,.01f,.29f},
 {182.35f,-.39f,.54f,10.06f,-.18f,.16f,.18f,.75f},
 {183.16f,.08f,.82f,10.13f,-.23f,1.04f,.22f,.53f},
 {184.39f,.77f,.52f,10.21f,.12f,1.81f,.27f,.42f},
 {186.11f,1.11f,.12f,12.83f,.32f,.86f,.1f,.62f},
 {187.64f,.58f,-.33f,13.62f,.19f,-.67f,.07f,.54f},
 {189.81f,-.14f,-.066f,15.7f,-.04f,-.26f,.08f,.23f},
 {191.63f,-.75f,.49f,14.26f,-.25f,-.031f,0,.71f},
 {193.36f,-.35f,1.13f,13.98f,-.12f,0,.1f,.79f},
 {194.52f,.12f,.81f,11.33f,.19f,-1.95f,.22f,.63f},
 {195.95f,.43f,.22f,8.25f,.16f,-2.91f,.14f,.46f},
 {197.36f,.14f,-.27f,10.96f,.06f,-.74f,.18f,1.1f},
 {199.09f,-.74f,-.41f,12.31f,-.26f,.53f,.09f,.88f},
 {200.43f,-.39f,.12f,9.83f,-.16f,2.29f,.18f,.46f},
 {202.64f,.37f,.54f,13.46f,.13f,1.24f,.13f,.64f},
 {204.62f,.04f,.11f,15.91f,.02f,0,.11f,.3f},
 {206.78f,-.44f,.34f,14.48f,-.12f,-.47f,.19f,.13f},
 {208.82f,.15f,.61f,13.08f,.079f,.08f,.17f,0},
 {211.43f,.56f,.27f,15.27f,.11f,0,.17f,0}};
 int a=0;while(a+2<size(shots)&&t>shots[a+1].t)a++;
 auto look=[&](F View::*it){
   auto p=shots[max(0,a-1)],q=shots[a],r=shots[a+1],w=shots[min(int(size(shots))-1,a+2)];
   F len=r.t-q.t,f=sat((t-q.t)/len);
   F i=(r.*it-p.*it)/(r.t-p.t)*len,j=(w.*it-q.*it)/(w.t-q.t)*len;
   return mixF(q.*it,r.*it,smooth(f))+f*(1-f)*((1-f)*i-f*j)*.89f;
 };
 cam(look(&View::a),look(&View::b),look(&View::d),look(&View::r),{look(&View::x),look(&View::y),look(&View::z)},37.2f);
 k=.37f*ka;g=.21f*sn;
 F table=interval(184.76f,186.79f,199.22f,201.47f);
 if(table>0){lattice(music,table);if(table>=1)return;}
 F bow=interval(180.49f,182.59f,184.21f,186.36f);
 F echo=interval(194.71f,196.24f,198.88f,200.29f);
 bloom=.84f+.163f*coda;doff=5.3f+.71f*bow;
 auto L=[](int sign){return sign<0?0:1;};
 struct Cue {F src=0,recv=0,shake=0,red=0,blue=0;};
 Cue voices[2][29]{};
 auto journey=[](const LineNote&e){return (e.kind=='M'?.314f:.42f)+.096f*e.d-.0022f*(e.p-65);};
 for(auto e:music){
 F age=t-e.start;if(age<-.057f||age>1.61f)continue;
 bool answer=e.kind=='M';
 int from=(answer!=(e.start>=192.46f))?1:0;
 for(int i=0;i<2;i++){
 auto&q=voices[from^i][e.p-50];
 F dt=age-i*journey(e);
 if(dt<-.053f)continue;
 F value=e.w*smooth((dt+.032f)/.066f)*(1-smooth((dt-.54f*e.d)/.47f))*(i?.62f:1.f);
 F harm=value*cosf((35+.27f*e.p)*dt);
 q.shake+=harm;
 if(i)q.recv=max(q.recv,value);else q.src=max(q.src,value);
 if(answer)q.red=max(q.red,value);else q.blue=max(q.blue,value);
 }}
 // Mirrored resonators have a low nose and a tall outer spine. Front and back
 // flanges part to expose a string on a note. No horizontal bar in the gap.
 auto endpoint=[&](int l,F f,F level){
 F u=f*2-1;
 F voice=l>0?1-flip:flip;
 F lean=(.46f+.25f*sinf(.56f*s+l)+.54f*gather-.42f*echo)*(1-end);
 F lift=1;
 F sy=(1.07f+1.74f*smooth(f*.91f+.09f)+.18f*cosf(6*f+.61f*s))*(.54f+.46f*enter);
 F spread=2.25f+3.64f*f+.58f*gather+.37f*end+.29f*(1-enter);
 F x=spread+level*lean*(.54f+.48f*f)+.23f*sinf(f*PI*1.4f-.31f*s)*enter;
 F y=level*sy+.41f*sinf(f*PI*1.62f+.46f*s+l)*(.5f+.5f*enter)+l*.37f*sinf(s*.57f)+.14f*(voice-.5f);
 F z=.29f*cosf(f*3.86f+.34f*s+l)+l*level*(.66f*sinf(.42f*s)+.75f*gather-.63f*coda)*(.58f+.94f*f);
 F open=bow*(l>0?1.f:-.32f)+echo*(l<0?1.f:-.32f);
   // The two soundboards fan out in contrary motion in the short run.
   F sweep=bow*cosf(1.39f*(s-4.54f))-.71f*echo;
   x+=.42f*open*f+.59f*level*f*sweep;
   y+=l*1.17f*sweep*(.17f+.83f*f)+.23f*open*sinf(PI*f);
   z+=1.06f*sweep*l*(1-2*f);
   y+=.46f*level*open*(1-f)+.197f*ka*(1-end)*sinf(3.14f*f);
   z+=open*(1.21f-2.77f*f)+level*.53f*open;
   F fold=ramp(205.59f+f*.78f,209.17f+f*.46f);
   F xx=l*(.367f+5.138f*f+.77f*(1-ramp(207.63f,210.37f)));
   V key={xx,level*1.05f+.21f*cosf(.68f*xx+t),.28f*cosf(xx*1.24f+t)-.33f};
   return mixV({l*(x+7.42f*table),y*(1-.61f*table)+.38f*table,z*(1-end)},key,fold);
 };
 auto pin=[&](int l,int note){
 F v=(78-note)/28.f;
 F u=.19f+.59f*(1-v);
 return mixV(endpoint(l,v,-1),endpoint(l,v,1),u);
 };
 F fade=(1-shut)*(1-smooth((table-.28f)/.51f));if(table>.001f&&fade<.001f)return;
 for(int l:{-1,1}){
 F side=l>0?1-flip:flip;
 // A pair of sharp tapering rims, routed along the actual string anchors.
 for(int sign:{-1,1}){
 V last=endpoint(l,0,sign);
 for(int j=1;j<=90;j++){
 F v=j/90.f;
 V p=endpoint(l,v,sign);
 V shift=Y*(sign*fade);
 V middle=(last+p)*.5f;
 V axis=unit(p-last);
 V depth=unit(cross(axis,Y))*F(l);
 V normal=unit(cross(depth,axis));
 auto q=Basis{middle,axis,normal,depth};
 F length=mag(last-p)+.007f;
 auto hull=q.move({0,sign*l*.114f*fade,0});
 hull.box({},{length,.213f*fade,.47f*fade},18);
 hull.box({0,0,.25f*fade},{length,.154f*fade,.049f*fade},sign==1?20:21);
 hull.box({0,sign*l*.082f*fade,.286f*fade},{length,.026f*fade,.025f*fade},sign==1?13:15,.32f);
 for(int d=0;d<3;d++){
 F bulge=.143f*d+(.26f+.152f*d)*sinf(v*PI);
 V delta=shift*(bulge+.158f)-Z*(.17f+.118f*d)*fade;
 rod(last+delta,p+delta,(d==0?.076f:.032f)*fade,d==0?20:d==1?21:19);
 }
 last=p;
 }}
 for(int j=0;j<29;j++){
 F f=j/28.f;
 int note=78-j;
 auto r=voices[L(l)][note-50];
 F resonant=0;
 for(auto& e:music){
   F age=t-e.start;if(age<0||age>.78f)continue;
   int side=((e.kind=='M')!=(e.start>=192.46f))?1:-1;
   if(side!=l)continue;
   F dist=abs(e.p-note);
   F wait=age-dist*.014f;
   F hit=smooth(wait/.073f)*(1-smooth((wait-.09f)/.27f));
   resonant=max(resonant,hit*e.w*expf(-.097f*dist));
 }
 F v=max(r.src,r.recv),hot=smooth(1.31f*v);
 bool warm=r.red>r.blue;
 int color=warm?23:6;
 V bottom=endpoint(l,f,-1),top=endpoint(l,f,1);
 V axis=unit(top-bottom);
 V front=unit(cross(X,axis)),across=cross(axis,front);
 F length=mag(top-bottom);
 // Resonant comb: a narrow back leaf and a suspended front string. Each
 // excursion is normal to the soundboard; pitches cannot change lanes.
 Basis foot{bottom,across,axis,front};
 auto leaf=foot.move({0,0,-.34f}).turn(0,0,-.167f-.19f*r.src+.326f*resonant);
 F len=length*(.47f+.124f*sin(f*7.3f-.45f*s+l)+.34f*resonant);
 leaf.box({0,.5f*len,0},{.105f*fade,len,.174f*fade},j%4==2?21:19);
 leaf.box({0,.5f*len,.089f*fade},{.089f*fade,len,.014f*fade},j%7==0?13:21);
 leaf.box({0,len,0},{.104f,.107f*fade,.187f*fade},warm?23:15,.47f+2.24f*v);
 leaf.box({0,len*(1-.5f*hot),.101f*fade},{.083f*fade,len*hot,.019f*fade},color,1.24f*v);
 for(int edge=0;edge<2;edge++){
 auto q=foot.move({0,edge?length:0,0});
 F w=(.121f-.028f*edge)*fade;
 q.box({0,0,-.047f},{w,.211f*fade,.432f*fade},j%4?13:19);
 q.box({0,0,.173f},{w*.65f,.102f*fade,.025f},18);
 q.box({0,0,.191f},{w*.38f,.069f*fade,.019f},color,v*2.42f);
 }
 for(int lane=-1;lane<=1;lane++){
 V prev=bottom+across*(.029f*lane)+front*(.148f*fade);
 for(int d=1;d<=21;d++){
 F a=d/21.f;
 F wave=sinf(a*PI)*(.255f*r.shake+.141f*v*sinf(PI*a*4+36*t));
 V pt=mixV(bottom,top,a)+across*(.029f*lane)+front*((.148f+wave*(1+.44f*lane))*fade);
 rod(prev,pt,(lane?.014f:.028f+.021f*v)*fade,lane==0&&v>.09f?color:lane?19:20,.051f+2.81f*v);
 prev=pt;
 }}
 V trigger=pin(l,note)+front*(.16f*fade);
 F shift=.106f*r.src;
 auto mark=Basis{trigger,across,axis,front};
 mark.box({-.5f*l*shift,0,.062f},{(.073f+shift)*fade,.083f*fade,.127f*fade},18);
 mark.box({-l*shift,.003f,.133f},{.074f*fade,.094f*fade,.028f},v>.05f?color:20,v*2.4f);
 if(hot>.01f)mark.box({0,0,.127f},{.039f*fade,hot*length*.32f,.031f*fade},color,hot*1.7f);
 }
 // Four low courses run along the underside, never across the opening.
 for(int j=0;j<4;j++){
 V prev{};
 for(int i=0;i<=60;i++){
 F u=i/60.f;
 F value=subAt(.41f*(l<0?u:1-u));
 V p=endpoint(l,u,-1)+V{0,-.289f-.091f*j-.44f*sinf(PI*u)-.114f*value,.08f*j};
 if(i)rod(prev,p,.029f*fade,j==0?16:21,value*.64f);
 prev=p;
 }}
 }
 // A bow stroke launches a travelling deformation between two fixed
 // pitches. It passes along each course, settles, and leaves the gap clear.
 for(const auto&e:music){
   F dt=t-e.start;if(e.start>206.2f)continue;
   if(dt<0||dt>1.78f)continue;
   bool ans=e.kind=='M';
   int l=(ans!=(e.start>=192.46f))?1:-1;
   F duration=journey(e);
   F phase=dt/duration;
   F volume=e.w*smooth(dt/.056f)*(1-smooth((dt-duration-.26f*e.d)/.41f))*(1-ramp(207.25f,208.79f));
   F tuck=1-smooth((table-.054f)/.217f);volume*=tuck;if(volume<.007f)continue;
   V from=pin(l,e.p)+Z*.41f,to=pin(-l,e.p)+Z*.41f;
   F height=(e.p-64)/14.f;
   int count=ans?13:e.lead?7:3;
   for(int strand=0;strand<count;strand++){
      F offset=strand/float(count-1)*2-1;
      F direction=ans?1.f:-1.f;
      auto path=[&](F f){
       F radiate=sinf(PI*f);
       F belly=expf(-17.f*(f-phase)*(f-phase));
       F vib=cosf(6*PI*f-11*dt+offset*1.21f);
       F wave=volume*belly*(.41f+.18f*vib);
       V p=mixV(from,to,f);
       p.y+=radiate*((.78f+.47f*bow+.23f*echo)*direction+.58f*height+(.34f+.44f*belly+.22f*bow)*offset+direction*wave)
         +.27f*sinf(2*PI*f)*sinf(1.92f*dt+e.p*.25f);
       p.z+=radiate*(.92f+.33f*height+.43f*offset+.34f*sinf(PI*f+dt*4+e.p*.6f)+wave);
       return p;
      };
      V prev=from;
      for(int i=1;i<=66;i++){
       F f=i/66.f;V next=path(f);
       F brightness=volume*(.24f+.98f*expf(-37*(f-phase)*(f-phase))+.61f*expf(-7*abs(phase-1)));
       F size=(abs(offset)<.08f?.044f:.021f)*(.2f+.84f*volume)*(.71f+.51f*brightness);
       F extent=smooth((phase*1.92f+.044f-f)/.119f)*smooth((tuck-f+.052f)/.136f);
       if(extent>.001f)
        rod(prev,next,size*extent,ans?(strand%3?23:17):(strand%2?16:15),brightness*(e.lead?2.32f:1.48f));
       prev=next;
      }
   }
 }
 // Start the real sixteen-key mechanism underneath the folding bridges.
 if(t>=207.41f){
   F y0=yaw,p0=pitch,r0=roll,d0=dist,v0=fov,b0=bloom,ambient=light;
   V c0=target,sun=lamp;
   signature(true);
   F join=ramp(208.28f,211.42f);
   cam(mixF(y0,yaw,join),mixF(p0,pitch,join),mixF(d0,dist,join),mixF(r0,roll,join),mixV(c0,target,join),mixF(v0,fov,join));
   lamp=mixV(sun,lamp,join);bloom=mixF(b0,1.f,join);light=mixF(ambient,.001f,join);
   doff=mixF(doff,3.2f,join);wide=mixF(wide,23,join);fog=mixF(fog,.66f,join);exposure=mixF(.84f,.82f,join);
 }
}
