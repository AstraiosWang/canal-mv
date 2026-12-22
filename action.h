// A physical anticipation followed by a faster recoil. The mallet meets the
// surface on the attack, rather than starting from rest at that moment.
F drive(char ch,int note=-1,F advance=.085f,F release=.135f)const{
 auto&b=score.tr[ch].a;F m=0;
 for(int j=min((int)b.size()-1,idx[ch]+3);j>=idx[ch]-6;j--){
 auto&e=b[j];F u=t-e.t;if(u>release)break;
 if(u< -advance||(note>=0&&note!=e.p))continue;
 F rise=u<0?powf(1+u/advance,1.65f):powf(1-u/release,2.2f);
 m=max(m,rise*(.74f+.26f*e.w));
 }
 return m;
}
void hex(Basis b,F r,int mat=2){
 b.disk({},r,.07f,mat);
 b.disk({0,0,.041f},r*.54f,.021f,1);
 b.box({0,0,.055f},{r*.82f,r*.13f,.009f},2);
}
void actionUnit(Basis q,F force,F light,F shake,F ht,int j){
 // Paired steel strings held by a split bridge.
 for(int i:{-1,1}){
 F x=.055f*i;
 V prev{x,-1.57f,0};
 for(int l=1;l<=20;l++){
 F u=l/20.f,m=shake*sinf(u*PI);
 V p{x+.052f*m,-1.57f+(ht+1.57f)*u,.044f*m};
 q.rod(prev,p,.023f,light>.16f?6:11,light*1.97f);
 prev=p;
 }
 for(F y:{-1.61f,ht}){
 q.disk({x,y,-.058f},.051f,.189f,2);
 q.disk({x,y,.032f},.023f,.015f,10);
 }}
 q.box({0,ht+.021f,-.24f},{.303f,.35f,.28f},j%3?1:9,.0f,12);
 q.box({0,ht-.223f,-.055f},{.22f,.037f,.062f},light>.23f?6:2,light*1.76f);
 F a=.61f*(1-force);
 // Pivot at the foot of the tine, with the hammer above the strings.
 Basis arm=q.move({0,-1.39f,.237f}).turn(0,0,a);
 arm.box({0,.638f,0},{.103f,1.29f,.104f},2);
 arm.box({0,.52f,.064f},{.053f,.947f,.032f},9);
 arm.box({0,.33f,0},{.192f,.354f,.243f},1,0,10);
 if(j<13||j>=29)arm.box({0,1.34f,0},{.287f,.373f,.284f},j%5==0?4:11,0,0,.033f);
 arm.box({0,1.34f,-.171f},{.262f,.33f,.06f},10);
 if(j<13||j>=29)arm.box({0,1.363f,.149f},{.218f,.053f,.019f},light>.13f?6:9,light*2.26f);
 if(j<13||j>=29)arm.box({0,1.26f,.151f},{.125f,.019f,.02f},1);
 q.shaft({-.206f,-1.39f,.237f},{.206f,-1.39f,.237f},.106f,9);
 q.shaft({.118f,-1.39f,.237f},{.148f,-1.39f,.237f},.133f,2);
 q.shaft({-.146f,-1.39f,.237f},{-.122f,-1.39f,.237f},.133f,2);
 q.box({0,-1.75f,.22f},{.29f,.4f,.34f},1);
 hex(q.move({0,-1.75f,.425f}),.093f);
}
F detach(int i){return ramp(3.18f+.039f*i,4.41f+.039f*i);}
Basis cap(int i){
 int j=13+i;
 F retreat=ramp(.78f,4.96f);
 auto frame=turn(.156f-.11f*retreat,-.03f);
 auto q=frame.move({(j-21)*.419f,0,0});
 return q.move({0,-1.39f,.237f}).turn(0,0,.61f*(1-drive('P',45+j,.125f,.201f))).move({0,1.34f,0});
}
void overture(){
 F retreat=ramp(.78f,4.96f);
 F pitchPan=-3.12f+3.28f*ramp(.18f,1.96f)+.97f*ramp(2.19f,4.98f)+1.48f*interval(.85f,1.6f,2.35f,3.54f);
 light=.002f;exposure=.77f;doff=8.85f;focus=-.32f;wide=16;
 lamp={-5,4,2.9f};bloom=.68f;fog=1.19f;
 cam(-.81f+1.29f*retreat,.08f+.37f*sin(t*.53f),4.15f+7.85f*retreat+3.74f*interval(.87f,1.52f,2.43f,3.8f),-.26f+.38f*retreat,{pitchPan,.115f+retreat*.22f,.16f},32.81f);
 // A restrained tracking shot across the hammers before the title.
 F drop=ramp(3.64f,5.07f);
 auto frame=turn(.156f-.11f*retreat,-.03f).move({0,-11.22f*drop,-1.87f*drop});
 frame.box({0,-1.98f,-.056f},{18.71f,.343f,.782f},0,0,13);
 frame.box({0,-2.18f,.17f},{18.62f,.064f,.36f},2);
 frame.box({0,-2.11f,.338f},{18.77f,.036f,.042f},5,.41f);
 frame.box({0,.31f,-1.21f},{19.12f,9.74f,.71f},10,0,6);
 for(int i=0;i<43;i++){
 int note=45+i;
 F x=(note-66)*.419f;
 F a=drive('P',note,.125f,.201f);
 F m=response('P',note,.57f,0,.061f,.41f);
 F left=response('U',note-22,.71f,0,.066f,.42f);
 F wiggle=m*cosf(2*PI*(7+.23f*i)*t);
 Basis b=frame.move({x,0,0});
 F ht=3.95f-x*.157f+.35f*cosf(.6f*x);
 actionUnit(b,a,m,wiggle,ht,i);
 b.box({0,.18f,-.64f},{.365f,7.81f,.36f},i%7?0:1,0,15);
 b.box({0,.2f,-.458f},{.024f,7.72f,.015f},left>.073f?6:9,2.35f*left);
 b.box({0,-2.93f,-.13f},{.269f,.92f,.24f},i%5?9:4);
 for(int j=0;j<4;j++){
 F y=-2.52f-j*.15f;
 b.box({0,y,.012f},{.182f,.032f,.051f},left>.15f?6:2,left*1.74f);}
 if(m>.012f){
 F w=(1-smooth((t-hit('P').t)/.37f));
 b.box({0,.51f,.084f},{.018f,.42f*m,.019f},6,m*2.3f);
 }
 }
}
#include "escapement.h"
#include "poly.h"
