struct Basis{
 V p{0,0,0},x{1,0,0},y{0,1,0},z{0,0,1};
 V dir(V q)const{return x*q.x+y*q.y+z*q.z;}
 V at(V q)const{return p+dir(q);}
 Basis turn(F a,F b=0,F c=0)const{
 Basis o=*this;
 auto rotate=[](V&x,V&y,F a){if(!a)return;V t=x*cosf(a)+y*sinf(a);y=y*cosf(a)-x*sinf(a);x=t;};
 rotate(o.x,o.y,a);rotate(o.z,o.x,b);rotate(o.y,o.z,c);return o;}
 Basis move(V q)const{return {at(q),x,y,z};}
 void box(V q,V d,int col,F glow=0,F hatch=0,F bev=.021f)const{
 if(min({d.x,d.y,d.z})<.0006f)return;
 F m=min({d.x,d.y,d.z})*.5f;
 if(m<.036f)bev=0;
 dataI.push_back({pack(at(q),col),pack(x,glow),pack(y,hatch),pack(z,0),pack(d*.5f,min(bev,m*.54f))});
 }
 void disk(V pos,F r,F dep,int mat,F glow=0,F hatch=0,bool high=false)const{
  if(r<.0002f||dep<.0002f)return;
  dataI.push_back({pack(at(pos),mat),pack(x,glow),pack(y,hatch),pack(z,0),{r,r,dep*.5f,high?-2.f:-1.f}});
 }
 void band(F r,F width,F depth,int mat,F energy=0,F sweep=2*PI,F slope=0)const{
 if(width<.0005f||sweep<.0005f)return;
 dataI.push_back({pack(p,mat),pack(x,energy),pack(y,sweep),pack(z,slope),{r,width*.5f,depth*.5f,-4}});
 }
 void orb(F radius,F e=0)const{
 dataI.push_back({pack(p,22),pack(x,e),pack(y,0),pack(z,0),{radius,radius,radius,-5}});
 }
 void shaft(V start,V end,F r,int mat,F glow=0)const{
  auto dirZ=unit(end-start),dirX=unit(cross(fabs(dirZ.y)<.92?Y:X,dirZ));
  auto dirY=cross(dirZ,dirX);
  Basis b{at((start+end)*.5f),dir(dirX),dir(dirY),dir(dirZ)};
  b.disk({},r,mag(end-start),mat,glow);
 }
 void rod(V a,V b,F r,int col,F glow=0,F h=0)const{
 V f=unit(b-a),up=fabs(f.y)>.97?Z:Y;
 V g=unit(cross(up,f)),u=cross(f,g);
 Basis v{at((a+b)*.5f),dir(g),dir(u),dir(f)};v.box({0,0,0},{r,h>0?h:r,mag(b-a)},col,glow,0,0);
 }
};
struct World:Basis{
 bool exterior()const{F a=score.shots[id].t;return a>149.07f;}
 bool recital=false;
 bool keysFX=false;int lens=0;
 int idx[128]={},id,v;char sec;
 F t,u,age,len,k,n,g,h,ba,powP,attack,aa,light,fog,exposure,focus,roll,doff,fade,bloom,wide;
 F yaw,pitch,dist,fov,split,delta,stagger;
 V target,lamp;
 Event hit(char c,int j=0)const{return score.tr[c].a[idx[c]-j];}
 F amp(char c,F decay=.117f,int j=0)const{auto e=hit(c,j);return e.w*expf(-(t-e.t)/decay);}
 F tone(Event e,F tail=.25f)const{
 F a=t-e.t;return (1-smooth((a-e.d)/tail))*(.73f+.27f*expf(-10*a))*e.w;
 }
 F key(char c,int p,F tail=.27f,F spread=1.1f,F delay=0)const{
 F z=0;
 for(int j=0;j<24;j++){auto e=hit(c,j);F a=t-e.t-delay;if(a>2.1f)break;if(a<0)continue;
 F d=(e.p-p)/spread;z=max(z,e.w*(1-smooth((a-e.d)/tail))*expf(-d*d)*(.5f+.62f*expf(-10*a)));}
 return z;
 }
 void cam(F a,F b,F d,F r=0,V q={},F lens=36){
 yaw=a;pitch=b;dist=d;roll=r;target=q;fov=lens;
 }
 void optics(){
 F heading=yaw,el=pitch;
 V dir={sinf(heading)*cosf(el),sinf(el),cosf(heading)*cosf(el)};
 V right={cosf(heading),0,-sinf(heading)};
 V up=cross(dir,right);
 V origin=target+dir*(dist*(1-.026f*k-.011f*g))+up*(.012f*n)+right*(.009f*n);
 up=up*cosf(roll)+right*sinf(roll);
 auto VP=XMMatrixLookAtRH(XMLoadFloat3(&origin),XMLoadFloat3(&target),XMLoadFloat3(&up))*XMMatrixPerspectiveFovRH(fov*PI/180,16.f/9,.10f,112);
 XMStoreFloat4x4(&pa.proj,VP);
 V L=unit(lamp),at=target+L*32;
 auto shadow=XMMatrixLookAtRH(XMLoadFloat3(&at),XMLoadFloat3(&target),XMLoadFloat3(&Y))*XMMatrixOrthographicRH(wide,wide,.1f,73);
 XMStoreFloat4x4(&pa.light,shadow);
 pa.eye=pack(origin,t);pa.sun=pack(L,0);pa.dim={1.f/W,1.f/H,F(W),F(H)};
 pa.beat={k,n,g,h};pa.amb={light,bloom,fog,doff*W/1920};
 pa.aim={dist+focus,t*.4f,exposure*(1+.09f*k+.07f*g),fade};pa.extra={split,delta,stagger,F(A)};
 }
 void run(F tm,int force=-1){
 t=min(END-.001f,tm);id=0;while(score.shots[id+1].t<t)id++;
 if(force>=0)id=force;
 auto sh=score.shots[id];v=sh.v;sec=sh.s;age=t-sh.t;len=score.shots[id+1].t-sh.t;u=sat(age/len);
 for(char ch:string("KNXHBUPCMLR"))idx[ch]=score.tr[ch].at(t);
 k=amp('K',.106f);n=amp('N',.082f);g=amp('X',.095f);h=amp('H',.075f);
 ba=score.power(t,0);powP=score.power(t,1);aa=score.power(t,2);
 attack=amp('P');
 target={};lamp={-4,7,3};light=.014f;fog=.66f;exposure=.91f;focus=0;doff=3.2f;bloom=1;
 fade=smooth((t-.26f)/.23f)*(1-smooth((t-237.53f)/1.36f));
 split=delta=stagger=0;wide=23;
 cam(.46f,.39f,14);pa.glass={0,0,0,0};
 if(sh.t>=58.487f&&sh.t<61.473f)sec='C';
 if(sec=='F'&&sh.t>160&&sh.t<165)sec='G';
 if((sec=='F'&&sh.t>205)||(sec=='I'&&t<211.74f))sec='H';
 if(sec=='F'&&sh.t>70&&sh.t<90)sec='D'; switch(sec){
 case 'A':case 'B':case 'E':case 'I':case 'J':piano();break;
 case 'F':percussion();break;
 case 'C':harp();break;
 case 'D':orchestra();break;
 case 'G':chords();break;
 case 'S':solo();break;
 case 'H':duet();break;
 }
 if(keysFX&&sec!='A'&&pa.glass.x==0&&sec!='E'&&!(sh.t>115&&sh.t<134)){
   F beat=stroke('N',.046f);
   if(beat>.005f){
    F x=-5.21f+10.42f*beat;
    box({x,-2.07f,.94f},{2.54f*beat,.018f+.018f*beat,.025f},7,1.72f*beat);
    box({-.18f,-2.13f,.94f},{12.44f*beat,.017f,.018f},6,beat);
   }
   for(int j=0;j<7;j++){
    auto e=hit('H',j);F dt=t-e.t;if(dt>.82f)break;
    F amp=e.w*(1-smooth(dt/.82f));
    F x=-4.45f+(e.id%17)*.54f;
    V pos{x,2.28f,.37f};
    if(sec=='B'&&score.shots[id].t<30)pos.y=2.94f;
    rod(pos,pos+V{.138f,.297f,.032f}*amp,.026f,light>.2f?1:6,amp);
   }
 }
 if(sec!='S'&&sec!='C'&&!recital&&!(t>15.15f&&t<16.57f)&&!(t>44.97f&&t<46.03f)&&!(sec=='G'&&exterior())&&!(sec=='S'&& (v==1||v==2||v==3||v==7||v==8||v==9||v==13||v==4||v==5||v==12))&&sec!='F'&&!keysFX&&sec!='J'&&sec!='A'&&sec!='D'&&sec!='I'&&sec!='H'&&!(sec=='B'&&dist<7.2f))drum();
 polish();
 // Align outgoing and incoming camera velocities. Ease the gain, not the onsets.
 F link=max({interval(113.88f,115.22f,118.85f,119.62f),interval(26.22f,27.31f,29.04f,29.68f),interval(36.72f,37.68f,38.89f,39.86f),interval(43.61f,44.72f,46.78f,47.61f),interval(130.05f,131.03f,132.71f,133.18f),interval(143.04f,144.15f,145.86f,146.52f)});
 if(link>0){
  k=mixF(k,stroke('K',.08f)*.24f,link);n*=1-link;g*=1-.77f*link;
 }
 if(sec=='B'&&t>26.2f&&t<29.5f){
  F q=ramp(26.52f,29.1f);yaw=mixF(yaw,-.42f,q);pitch=mixF(pitch,-.72f,q);roll=mixF(roll,.14f,q);
 }
 if(sec=='B'&&t>37&&t<39.37f){
  F q=interval(37.03f,38.09f,38.36f,39.37f);
  yaw*=1-q;pitch=mixF(pitch,.1f,q);roll*=1-q;dist=mixF(dist,14.3f,q);
 }
 if(t>43.76f&&t<47.22f){
  F q=interval(43.76f,45.1f,45.86f,47.22f);
  yaw=mixF(yaw,.29f,q);pitch=mixF(pitch,.335f,q);roll=mixF(roll,.06f,q);
  target=mixV(target,{0,0,0},q);dist=mixF(dist,13.f,q);light=mixF(light,.88f,q);
 }
 if(sec=='B'&&t>130.3f&&t<133.f){
   F u=ramp(130.32f,132.65f);pitch-=.28f*u;dist-=.88f*u;roll-=.155f*u;
 }
 if(sec=='B'&&t>143.27f&&t<146.f){
   F u=ramp(143.27f,145.76f);pitch=mixF(pitch,-.84f,u);yaw=mixF(yaw,-.77f,u);roll=mixF(roll,.168f,u);
 }
 if(sec=='F'&&t>147.41f&&t<150.f){
   F u=ramp(147.41f,149.46f);pitch=mixF(pitch,0,u);yaw=mixF(yaw,0,u);roll=mixF(roll,.18f,u);target=target*(1-u);
 }

 // Keep the exposure on both negative spaces matched before the edit.
 auto grey=[&](F a,F b,F dark,F bright){
    F c=mixF(sqrtf(dark),sqrtf(bright),ramp(a,b));light=c*c;
 };


 if(t>115.096f&&t<117.21f)grey(115.096f,117.21f,.001f,.88f);
 if(t>131.01f&&t<134.05f)grey(131.01f,134.05f,.88f,.69f);
 if(t>134.05f&&t<135.36f)grey(134.05f,135.36f,.69f,.83f);
 // A common axial move eases into the drum, then continues through the centre.
 F motion=interval(27.74f,28.85f,28.91f,29.94f)+interval(131.23f,132.14f,132.23f,133.17f)
   +interval(147.94f,149.05f,149.21f,150.23f)+interval(175.09f,176.19f,176.33f,177.29f);
 if(motion>0){dist*=1-.042f*motion;roll*=1-.26f*motion;}
 optics();
 }
 void panel(Basis q,F w,F ht,F dep,int mat,F a,int seed){
 q.box({},{w,ht,dep},mat,.08f*a,seed%3==0?19:0);
 F side=w*.5f,top=ht*.5f,d=dep*.5f;
 q.box({0,top+.009f,0},{w*.83f,.018f,dep*.87f},mat==3?11:1,0,12);
 q.box({0,top+.021f,d*.74f},{w*.79f,.012f,.018f},a>.32?6:2,3*a);
 q.box({-side*.72f,0,d+.005f},{.012f,ht*.84f,.012f},mat==3?1:2);
 if(ht>.42f){
 q.box({0,-top+.12f,d+.01f},{w*.73f,.11f,.02f},10);
 q.box({0,-top+.12f,d+.025f},{w*.55f,.023f,.012f},a>.2?6:9,3*a);
 for(int j=0;j<4;j++)q.box({side*.56f,top-.076f-j*.043f,d+.01f},{j==0?w*.23f:w*.14f,.016f,.012f},mat==3?1:11);
 }
 }
 void bass(Basis base,F size,int form=0){
 if(t>208.18f||t<15.6f)return;
 F energy=smooth((ba-.005f)*5.6f),hitB=amp('B',.23f);
 if(energy<.008)return;
 F clock=t*(form==1?4:3.23f);
 auto posB=[&](F x,F f){
 F delay=(x+12)*.029f;
 F v=score.power(t-delay,0),w=score.power(t-delay-.067f,0);
 F a=.38f*x-clock*.58f;
 F shape=.39f*sinf(a)+.14f*sinf(3*a+f)+.66f*(v-w);
 F s=(.33f+.47f*v)*size;
 return V{x,shape*size+s*sinf(f+a),s*cosf(f+a)};
 };
 for(int j=0;j<17;j++){
 F phase=2*PI*j/17;
 V p=posB(-12,phase);
 for(int i=1;i<=118;i++){
 F x=-12+i*(24.f/118);V q=posB(x,phase);
 F wave=fmodf(x-clock*2+6000,4.2f);
 bool lit=j%5==1||wave<.25f;
 base.rod(p,q,(lit?.022f:.084f)*size*energy,lit?6:j%4==0?4:j%2==0?2:1,lit?.25f+.9f*vary(x)+.6f*hitB:0,(lit?.022f:.082f)*size*energy);p=q;
 }}
 }
 F vary(F x){return score.power(t-(x+12)*.034f,0);}
 void drum(){
 // Horizontal guillotine and a shower of displaced pins on the snare.
 if(n>.045f){
 Basis w=move({0,(hit('N').id%5-2)*.54f,2.1f}).turn(hit('N').id%2?.125f:-.10f);
 for(int i=0;i<8;i++){
 F yy=(rnd(i+99)-.5f)*.42f*(1.2f-n);
 w.box({rnd(4*i)*12-6,yy,i*.034f},{i==0?27.f:4*rnd(i)+.32f,(i==0?.088f:.026f)*n,.03f},7,4*n);
 }
 for(int j=0;j<132;j++){
 F a=1-n;V p{(rnd(j*9)-.5f)*19,(rnd(31*j)-.5f)*a*a*3.1f,1.4f*rnd(3*j)*a};
 w.box(p,{.03f+.28f*rnd(18*j),.033f*n,.026f},j%5?11:7,3*n);}
 }
 for(int i=0;i<17;i++){
 auto e=hit('H',i);F a=t-e.t;if(a>1.1f)break;
 F m=amp('H',.38f,i);
 for(int j=0;j<8;j++){
 int l=1+e.id*37+j*7;F s=(l%2?1:-1);
 V q{(rnd(l)*2-1)*(5.8f+2*a),s*(1.89f+rnd(l+12)*1.5f+a),rnd(l+7)*3-.5f};
 rod(q,q+V{.16f,.44f,-.3f}*(.4f+m),.014f+.017f*m,m>.42f?6:2,m*2);
 }}
 }
 #include "moves.h"
 #include "ground.h"
 #include "scenes.h"
 #include "action.h"
};
