#include "current.h"
// Each unit carries one bar from the last chord through to the wordmark.
void signature(bool ending){
 F intro=ramp(208.28f,211.27f),stage=ending?intro:1;
 F clear=ending?ramp(213.25f,226.64f):1;
 F front=ending?ramp(218,231):1;
 F join=ending?ramp(228.13f,235.51f):1;

 F titleAlpha=ending?ramp(234.88f,236.85f):interval(5.54f,6.27f,7.47f,8.2f);
 F pan=ending?(1-front):0;
 F moveIn=ending?0:1-interval(5.01f,5.64f,8.2f,8.96f);
 light=ending?.001f:.004f;
 exposure=ending?.82f:.90f;
 lamp={-4,5,5};
 if(ending){
  F dolly=interval(211,215.65f,217.16f,224.49f);
  cam(.64f*pan*cosf((t-210)*.36f),.27f*pan+.33f*dolly,13.51f+pan*1.77f-5.65f*dolly,.21f*pan*sinf((t-212)*.42f),{.75f*dolly,.17f*pan,0});
  fade=1-smooth((t-237.55f)/1.42f);
 }else{
 if(t<6.45f)currentCamera();
 F face=1;
 F back=ramp(7.69f,9.55f);
 if(t>7.69f)keyboard();
 F blend=t<7?face:1-back;
 auto towards=[&](F &x,F dest){x=mixF(x,dest,blend);};
 towards(yaw,0);towards(pitch,0);towards(roll,0);towards(fov,36);
 towards(dist,13.32f+(.34f-.61f*ramp(4.6f,8.55f))*ramp(6.39f,8.15f));
 target=target*(1-blend);
 towards(light,.003f);towards(doff,3.1f);towards(focus,0);towards(fog,.66f);
 towards(exposure,.86f);towards(bloom,.76f);
 lamp=mixV(lamp,{-4,5,5},blend);
 }

 Stroke letteringPlan[16]{};
 int j=0;
 const F stem=.262f,cap=.234f,ht=2.35f,half=ht*.5f,x=.716f;
 auto token=[&](int glyph,F cx,F cy,F wid,F length,F angle=0,F shear=0){
 int i=j++;
 F index=(i-7.5f),xx=index*.734f;
 F m=ending?ramp(228.1f+.334f*i,231.08f+.334f*i):1;
 F release=ending?ramp(219.5f+.282f*i,225.6f+.21f*i):1;
 F in=ending?ramp(207.43f+fabsf(index)*.143f,210.17f+fabsf(index)*.133f):1;
 F a=response('P',53+1.62f*i,1.17f,0,.096f,.36f);
 F b=response('U',32+1.47f*i,1.04f);
 F level=(1-m)*in;
 F swing=.16f*cosf(index*.34f+t*1.54f)*pan;
 F dh=a*(.42f+.71f*(1-clear))-.21f*b;
 F depth=.28f*cosf(xx*1.24f+t)*pan;
 F rise=sin(PI*m);
 F braid=ending?1-ramp(207.63f,210.37f):0;
 V src={xx+copysignf(.77f*braid,index),dh+.21f*cosf(.68f*xx+t)*pan,depth+.35f*braid};
 V dest={2.117f*(glyph-2)+cx,cy+.14f,.03f};
 V pos=mixV(src,dest,m)+V{0,(i%2==0?1.f:-1.f)*(.52f*rise+.0f*moveIn),(.45f+(i%3)*.62f)*rise};
 auto bar=move(pos).turn(angle*m,0,swing);
 bar.y=bar.y+bar.x*(m*shear);
 F height=mixF(2.08f+.34f*a,length,m)*smooth(in*3.8f);
 F breadth=mixF(.643f,wid,m)*in;
 F thick=.71f*(1-smooth(m*3))+.148f*smooth(m*3)+(i%3)*.003f*(1-m);
 if(!ending){
 F open=ramp(7.57f+.03f*(15-i),8.77f+.03f*(15-i));
 F form=1-open;
 if(t<6.45f){
    letteringPlan[i]={dest,wid,length,angle,shear,glyph};
    return;
 }
 if(t<7.5f){
    bar.box({},{wid,length,.148f},11,.01f,0,0);
    return;
 }
 F ax=(.075f+.31f*cosf(.84f*index*.679f-.91f*t))*(1-form);
 F ay=-.37f*(1-form),az=0,bw,bh,bt;
 V seat;
 {
 int j=2+2*i;F xk=(j-17)*.397f;
 F note=response('P',j+49,.67f,0,.081f,.39f);
 F hk=1.11f+.89f*note;
 F turnK=.13f*sinf(.83f*xk+.87f*t)-.28f*note;
 auto key=move({xk,.12f*cosf(t*.97f+.54f*xk)-.27f,0}).turn(0,0,turnK);
 seat=key.at({0,hk*.5f,0});az=turnK*(1-form);
 bw=.358f;bh=hk;bt=.493f;
 }
 F arc=sin(PI*form);
 V center=mixV(seat,dest,form)+V{0,(i%2?-.32f:.32f)*arc,(t<7.f?.31f+.68f*(i%3):.33f+.45f*(i%3))*arc};
 auto plate=move(center).turn(ax+form*angle,ay,az);
 plate.y=plate.y+plate.x*(form*shear);
 F shade=t>7.5f?smooth((open-.42f)/.56f):0;
 // Cobalt face gradually covers the ceramic when the title unfolds.
 F ww=mixF(bw,wid,form),hh=mixF(bh,length,form),zz=mixF(bt,.148f,form);
 plate.box({},{ww,hh,zz},shade>=.999f?0:11,.01f,0,.024f*(1-form));
 if(shade>.001f&&shade<.999f)plate.box({0,hh*(shade-1)*.5f,zz*.5f+.002f},{ww,hh*shade,.006f},0);
 return;
 }
 int mat=11;
 bar.box({},{breadth,height,thick},mat,.014f,0,.038f*(1-m));
 if(!ending) return;
 F dense=level*(1-release)*ramp(208.62f,211.25f);
 if(dense>.001f){
 F gap=.44f+(.77f*stage+.43f*b)*(1-release);
 // Fins hinge out, then slide back under the carrier.
 auto q=move(src).turn(0,0,swing);
 for(int l=0;l<7;l++){
 F xx=(l-3)*.088f,h=1.36f+(l%3)*.22f+1.36f*b;
 q.box({xx,-.91f-h*.5f*dense,-.22f},{.041f,h*dense,.072f},l%3?2:4,a*.41f,0,0);
 q.box({xx,.91f+h*.44f*dense,-.32f},{.058f,h*.89f*dense,.061f},l==3?6:9,a*.7f,0,0);
 }
 for(int l=0;l<5;l++){
 F dy=(l-2)*.349f;
 q.box({0,dy,-gap-.33f},{.59f,.26f*dense,.34f*dense},l%2?2:1,0,16);
 q.box({0,dy,-gap-.13f},{.44f,.018f*dense,.016f},6,a);
 }
 for(int l=0;l<3;l++){
 F y=(1.28f+.178f*l+.35f*a)*dense;
 q.box({0,y,.07f},{.62f,.078f*dense,.54f*dense},l==0?4:2);
 }}
 if(level>.001f){
 F off=thick*.5f+.014f;
 bar.box({0,height*.367f,off},{breadth*.78f,.023f*level,.024f*level},a>.32?6:9,a);
 bar.box({0,.1f,off},{breadth*.73f*level,1.16f*level*a,.012f},4,a*.42f);
 bar.box({0,-height*.397f,off},{breadth*.72f,.05f*level,.015f},10);
 }
 };
 auto hor=[&](int c,F l,F r,F y,F w){token(c,(l+r)*.5f,y,w,r-l,-PI*.5f);};
 auto upright=[&](int c,F x,F bottom,F top){token(c,x,(bottom+top)*.5f,stem,top-bottom);};
 auto Abar=[&](int g){
 F dx=.626f;
 token(g,-.398f,0,.281f,ht,0,dx/ht);
 hor(g,-.5f,.5f,-.324f,.199f);
 token(g,.398f,0,.281f,ht,0,-dx/ht);
 };
 upright(0,-x,-half,half);
 hor(0,-x,x+stem*.5f,half-cap*.5f,cap);
 hor(0,-x,x+stem*.5f,-half+cap*.5f,cap);
 upright(0,x,half-.59f,half-.13f);
 upright(0,x,-half+.13f,-half+.59f);
 Abar(1);
 upright(2,-x,-half,half);
 token(2,0,0,.293f,ht,0,-1.365f/ht);
 upright(2,x,-half,half);
 Abar(3);
 upright(4,-x,-half,half);
 hor(4,-x,x+.06f,-half+cap*.5f,cap);
 if(!ending&&t<6.45f)current(letteringPlan);
 if(titleAlpha>.003f)lettering(move({0,2.13f+.26f*(1-titleAlpha),.01f}),"ANOMALIE",.166f*titleAlpha,.24f*titleAlpha,.22f,3,0);
 if(ending&&t>210.29f&&t<228){
 F sw=(1-clear)*ramp(210.29f,211.71f);
 for(int l:{-1,1}){
 auto axis=move({0,l*(2.81f-.84f*clear)*stage,-1.08f});
 axis.box({},{13.77f*sw,.086f*sw,.14f},2);
 for(int z=0;z<85;z++)axis.box({(z-42)*.144f,0,0},{.026f,.18f*sw*(1+g*2+k),.06f*sw},z%4?1:6,k);
 }}
 if(!ending||join>.05f){
 F vis=ending?smooth((join-.38f)/.58f):titleAlpha;
 for(int l=0;l<91;l++){
 F x=(l-45)*.112f,j=response('P',53+l*.28f,.84f);
 if(!ending)j=mixF(response('P',53+l*.28f,1.02f,0,.154f,.43f),j,ramp(7.4f,8.12f));
 F height=vis*((ending?.055f:.09f)+j*(ending?.34f:.43f+.34f*ramp(7.4f,8.12f))+.045f*rnd(l));
 box({x,-1.68f-height*.5f,0},{.052f,height,.041f},l%13==0?7:ending?5:4,j);
 }}
}
#include "timbre.h"
void piano(){
 if(sec=='I'||sec=='J'){
 signature(true);return;
 }
 if(sec=='A'&&t<9.56f){keysFX=true;signature(false);return;}
 if(sec=='B'||sec=='E'){
 F cue=score.shots[id].t;
 if(cue>=134.30f){keysFX=true;stream();return;}
 if(cue>=115.80f){keysFX=true;avenue();return;}
 if(cue>=38.3f){keysFX=true;drawline(false);return;}
 if(cue>=30.9f){keysFX=true;resonators();return;}
 if(cue>=23.54f){keysFX=true;channel();return;}
 }
 keyboard();
}
void keyboard(){
 bool first=sec=='A',back=t>110;
 F p=back?t-115.844f:t;
 F close=0,where=0;
 auto nearKeys=[&](F a,F b,F c,F d,F l,F r){
 F v=interval(a,b,c,d);close+=v;where+=v*(mixF(l,r,ramp(b-.34f,c+.24f))-66)*.397f;
 };
 nearKeys(.2f,.91f,1.66f,3.29f,61,69);
 nearKeys(9.02f,10.81f,12.38f,14.1f,63,59);
 nearKeys(17.82f,19.95f,21.96f,23.78f,65,59);
 nearKeys(34.49f,36.17f,37.78f,39.32f,61,69);
 nearKeys(41.6f,43.18f,44.46f,45.69f,69,67);
 nearKeys(119.91f,121.51f,123.92f,126.22f,75,71);
 nearKeys(136.92f,138.92f,140.2f,142.53f,70,65);
 F tilt=.29f*cosf(.363f*p)+.13f*sinf(.88f*p);
 F sweep=.127f*sinf(.5f*p);
 F height=.39f+.22f*sinf(p*.52f);
 F distance=14.38f+1.28f*cosf(.44f*p);
 F rack=(1-close)*.57f*sinf(p*.55f);
 cam(mixF(tilt,.21f*sinf(t*.79f),close),mixF(height,.32f,close),mixF(distance,4.54f,close),sweep*(1-.67f*close),{where+rack,mixF(.13f,.64f,close),.31f*close},mixF(36,32,close));
 light=first?.91f:back?.006f+.57f*interval(125.4f,129,132,134.7f):.69f-.679f*interval(25.76f,29.3f,38.31f,41.56f);
 exposure=.84f;doff=4.6f+3*close;lamp={-4,6,3};
 F wing=first?0:1;
 F rim=interval(15.43f,15.65f,16.14f,16.61f)*(stroke('N',.07f)+.38f*stroke('B',.08f));


 for(int i=0;i<35;i++){
 F x=(i-17)*.397f;
 F m=response('P',i+49,.67f,0,.081f,.39f),low=response('U',i+30,.93f);
 F y=.12f*cosf(t*.97f+.54f*x)-.27f;
 F h=1.11f+.89f*m;
 if(rim>.002f)for(int j=0;j<4;j++){
 F shift=cosf(x*1.04f+j*.53f+t*42)*rim;
 box({x,-1.57f-.05f*j+.12f*shift,.2f},{.375f,.028f*rim,.038f},j==0?7:4,.95f*rim);
 }

 auto b=move({x,y,0}).turn(0,0,.13f*sinf(.83f*x+.87f*p)-.28f*m);

 int mat=first?0:back?3:((i%7==2||i%7==5)?9:11);
 bool bridge=first&&t<9.56f;
 bool carrier=i>=2&&i<=32&&i%2==0;
 if(bridge){
 F show=carrier?ramp(8.78f+.03f*(16-i/2),9.07f+.03f*(16-i/2)):ramp(8.31f+.017f*(34-i),8.95f+.017f*(34-i));
 if(show<.001f)continue;
 if(!carrier)b.y=b.y*show;
 b.x=b.x*show;
 }
 if(!bridge||!carrier)b.box({0,h*.5f,0},{.358f,h,.493f},mat,.01f,i%6==0?16:0,.024f);
 b.box({0,h*.5f,.26f},{.308f,h*.93f,.017f},4,.42f*m,0,0);
 if(m<.02f)b.box({0,h*.5f,.279f},{.32f,h*.96f,.017f},mat);
 else b.box({0,h*.5f+.5f*m*h*.96f,.279f},{.32f,h*.96f*(1-m),.017f},mat);
 b.box({0,h+.011f,0},{.333f,.017f,.452f},m>.12f?6:2,2.41f*m);
 b.box({0,h-.094f,.295f},{.274f,.029f,.018f},m>.1f?6:9,1.34f*m);
 for(int l=0;l<5;l++)b.box({-.119f+l*.059f,.086f,.296f},{.019f,.054f+(l==0?.054f:0.f),.011f},i%4==0&&l==0?7:2);
 b.box({0,-.25f-.51f*low,0},{.349f,.34f+1.03f*low,.476f},low>.18f?4:9,low*.33f,12);
 for(int l=-1;l<=1;l++)b.box({l*.107f,-.61f-low,-.07f},{.023f,.93f+low*.8f,.028f},l==0?1:2);
 if(wing>0){
 F d=response('U',30+i,.99f,.063f);
 Basis q=move({x,.25f*cosf(x*.45f+p),-1.39f}).turn(0,0,.43f*cosf(p*.76f+x*.45f));
 panel(q.move({0,d*.38f-.08f,0}),.322f,2.14f+d*2.11f,.53f,back?1:3,d,i);
 if(back)for(int z=0;z<6;z++)q.box({0,1.19f+1.48f*d+z*.083f,0},{.31f,.026f,.39f},z%3?2:4,d);
 }
 }
 // A note-to-note bridge in front of the playing surfaces. Reveal left or right as actually played.
 if(close>.03f){
 for(int j=0;j<6;j++){
 Event e=hit('P',j),old=hit('P',j+1);
 F a=t-e.t;if(a>.76f||e.t-old.t>.68f)break;
 int i=e.p-49,l=old.p-49;if(i<0||i>=35||l<0||l>=35)continue;
 F alpha=close*(1-smooth(a/.76f)),x=(i-17)*.397f,xx=(l-17)*.397f;
 F y=.36f+j*.137f,z=.67f+j*.033f;
 F x2=mixF(xx,x,smooth(a/.086f));
 F size=.016f*alpha;
 rod({xx,y,z},{x2,y,z},size,light>.5f?4:6,alpha*.6f);
 box({xx,y,z},{.027f,.116f*alpha,.022f},2);
 box({x2,y,z},{.047f,.105f*alpha,.026f},j==0?7:5,alpha*.67f);
 }}
 if(!first){ground(move({0,-1.74f,.06f}),.57f,0);motes(178,18,7,attack);}
}
