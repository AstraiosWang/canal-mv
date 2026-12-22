#include "solo.h"
#include "drive.h"
void lettering(Basis p,const string& text,F ww,F ht,F gap,int mat,F impulse){
 for(int i=0;i<text.size();i++){
 Basis b=p.move({(i-(text.size()-1)*.5f)*(ww+gap),impulse*(i%2?1.f:-1.f)*.42f,0});
 auto line=[&](float a,float c,float d,float e){
 V l{(a-.5f)*ww,(c-.5f)*ht,0},r{(d-.5f)*ww,(e-.5f)*ht,0};
 auto bar=unit(r-l)*(.083f*ww);
 b.rod(l-bar,r+bar,.175f*ww,mat,.01f,.177f*ww);
 };
 auto hori=[&](F y){line(0,y,1,y);};
 auto vert=[&](F x){line(x,0,x,1);};
 switch(text[i]){
 case 'C':vert(0);hori(1);hori(0);line(1,1,1,.81f);line(1,0,1,.19f);break;
 case 'A':line(.02f,0,.46f,1);line(.54f,1,.98f,0);line(.19f,.36f,.81f,.36f);break;
 case 'N':vert(0);vert(1);{auto a=b;a.y=b.y-b.x*(ww/ht);a.box({},{ww*.184f,ht,.167f*ww},mat,0,0,0);}break;
 case 'L':vert(0);hori(0);break;
 case 'O':vert(0);hori(0);hori(1);vert(1);break;
 case 'M':vert(0);line(0,1,.5f,.44f);line(.5f,.44f,1,1);vert(1);break;
 case 'I':vert(.5f);break;
 case 'E':vert(0);hori(1);hori(0);line(0,.5f,.74f,.5f);break;
 }
 }}
#include "scoreV.h"
void breaks(){
 F val=max(k,max(g,n)),r=u-.5f;
 cam(.31f+.39f*r,.29f,14.2f-1.51f*u,.04f+.23f*r);
 light=.008f;exposure=.86f;
 if(v>=4){
 if(v==4)cam(.55f+r*.19f,.44f,10.4f-.48f*u,-.27f,{-1.6f,0,0});
 if(v==5)cam(-.62f,.19f+.14f*u,8.6f+.36f*u,.42f,{2.1f,0,0});
 if(v==6)cam(-.09f+.17f*u,.39f,15.41f-1.73f*u,.034f);

 }
 if(v==1)light=.68f;
 if(v==3)cam(.81f-.66f*u,.57f+.31f*r,13.1f,-.42f+.63f*u);
 for(int j=0;j<47;j++){
 F x=(j-23)*.31f;
 F level=0;
 for(char c:string("KNXCH")){
 auto&track=score.tr[c];F st=t-.068f*abs(x);auto e=track.a[track.at(st)];
 level+=e.w*expf(-(st-e.t)*9)*(c=='H'?.24f:.84f);}
 auto p=move({x,0,0}).turn(0,0,x*.17f+t*.68f);
 for(int l=0;l<19;l++){
 F ht=.18f+level*(.27f+2*rnd(j*21+l))+.57f*k;
 auto b=p.move({0,0,(l-9)*.267f});
 b.box({},{.23f,ht,.195f},l==9?4:l%3==0?1:9,0,14);
 b.box({0,ht*.5f+.048f,0},{.23f,.052f,.195f},l==9?7:6,level*1.3f);
 b.box({0,-ht*.5f-.045f,0},{.212f,.058f,.19f},l%4?11:7,val);
 if(l%4==0)b.box({0,ht*.5f+.5f,0},{.015f,1.4f*level,.016f},2);
 }}
 bass(move({0,-2.41f,.6f}),.61f);motes(611,18,11,val);
}
void harp(){
 // C and the first D shot share a continuous camera path. Each set
 // of three strands settles onto the same centre as the next fulcrum.
 F p=t-45.694f;
 F calm=ramp(48.11f,50.76f),merge=ramp(54.62f,59.63f);
 F into=ramp(58.78f,61.44f);
 F high=stroke('N',.066f),low=stroke('K',.087f);
 F yaw0=mixF(.49f*cosf(.52f*p),-.42f+.76f*ramp(49.1f,54.6f)-.91f*ramp(54.54f,60.44f),calm);
 F el=mixF(.35f+.19f*sinf(.59f*p),.189f+.22f*ramp(51.1f,56.23f)-.21f*merge,calm);
 F dst=mixF(13.3f-2.2f*sinf(.74f*p),13.18f-2.16f*interval(50,53.41f,54.58f,57.83f),calm);
 F tilt=mixF(-.08f+.16f*cosf(.47f*p),-.136f+.23f*sinf(.49f*p),calm);
 V centre={.65f*calm*sinf(.83f*p)-1.42f*merge,.12f*calm,0};
 cam(yaw0,el,dst,tilt,centre);
 if(t>58.76f){
    orchestra();
    cam(mixF(yaw0,yaw,into),mixF(el,pitch,into),mixF(dst,dist,into),mixF(tilt,roll,into),mixV(centre,target,into),36+.2f*into);
    for(auto &b:dataI){
     F x=b.p.x;
     F f=ramp(58.87f+.044f*abs(x),60.69f+.046f*abs(x));
     b.p.y*=f;b.p.z=mixF(-.67f,b.p.z,f);
     b.d.x*=f;b.d.y*=f;b.d.z*=f;b.d.w*=f;
    }
    dataI.erase(remove_if(dataI.begin(),dataI.end(),[](auto&i){return min({i.d.x,i.d.y,i.d.z})<.0006f;}),dataI.end());
 }
 light=.002f+.938f*(1-merge)*(1-merge);
 lamp=mixV({-4,4,6},{-3.5f,6.5f,3.5f},merge);
 exposure=.91f-.172f*merge;doff=3.2f+2.22f*merge;bloom=1-.28f*merge;wide=23-2*merge;
 // Decouple the dolly from instantaneous amplitude. Keep the physical impact.
 F soften=interval(45.99f,47.09f,60.21f,61.31f);
 k=mixF(k,.51f*low,soften)*(1-.68f*merge);g*=1-.75f*merge;n=0;
 for(int j=0;j<99;j++){
 int group=j/3-16;
 F x=mixF((j-49)*.148f,group*.393f+(j%3-1)*.127f,merge);
 F vanish=ramp(58.68f+.067f*abs(x),60.34f+.084f*abs(x));
 if(abs(group)>15)vanish=ramp(57.31f,58.54f);
 F a=(1-vanish)*(.042f+.958f*ramp(44.27f+.0076f*j,45.71f+.0093f*j));
 if(a<.005f)continue;
 F w=response('R',52+j/3,1.03f,0,.078f,.44f);
 F beat=0;
 for(int i=0;i<5;i++){
   auto e=hit('K',i);F dt=t-e.t-fabs(x)*.057f;
   beat+=e.w*smooth(dt/.069f)*(1-smooth((dt-.089f)/.34f));
 }
 F ht=(1.43f+1.06f*cosf(x*.67f+t*.84f)+1.32f*w+.34f*beat)*a;
 auto needle=move({x,.14f*beat*a,mixF(.58f*sinf(t+x*.77f),-.07f,merge)-.48f*vanish})
   .turn((.13f+.041f*sinf(p*.88f))*(1-merge),.06f*(1-merge),.16f*sinf(t*.88f+x)*(1-merge));
 needle.box({},{.023f*a,ht*2,.042f*a},0,0,-100.f-ramp(56.69f,58.73f));
 needle.box({0,ht,0},{.118f*a,.19f*a,.16f*a},w>.13f?23:19,w+high*.47f);
 F step=(.08f+.46f*subAt((49-j)*.009f+.45f)+.45f*beat)*a;
 needle.box({0,-ht,0},{.116f*a,.12f*a,.23f*a},2);
 needle.box({0,-ht-step*.5f-.065f*a,0},{.091f*a,step,.081f*a},14,beat);
 needle.box({0,-ht-step-.067f*a,0},{.12f*a,.063f*a,.192f*a},15,.31f+beat);
 needle.box({0,(.67f*sinf(x*1.1f+t)+w)*a,.1f*a},{.091f*a,(.35f+1.38f*w)*a,.67f*a},w>.1f?14:19,.1f+beat*.44f);
 for(int l=-2;l<3;l++)needle.box({0,-ht*l*.4f,0},{.054f*a,.032f*a,.07f*a},20,beat*.53f);
 }
}
