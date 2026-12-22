void motes(int count,F width,F depth,F power){
 for(int j=0;j<count;j++){
 V p{width*(rnd(51*j)-.5f),fmodf(rnd(j+2)*12+t*(.08f+.17f*rnd(j+451)),12)-6,depth*(rnd(j*7+4)-.6f)};
 F w=.006f+.025f*rnd(11*j+245);
 box(p,{w,w*(1+power*8*rnd(j)),w},j%8==0?6:11,.11f+power*.6f);
 }
}
void fin(Basis q,F ht,F wd,F punch,int j,int mat){
 // Each key is hinged above a rail. Three longitudinal strips share one pitch.
 F h=ht*.5f;
 q.box({0,h,-.13f},{wd,ht,.17f},mat,0,23);
 q.box({-wd*.47f,h,0},{wd*.095f,ht,.23f},mat==3?1:11);
 q.box({wd*.17f,h+.06f,0},{wd*.55f,ht,.19f},mat,.08f*punch,8);
 q.box({-wd*.25f,h,.018f},{wd*.13f,ht,.085f},punch>.25f?6:10,punch*2);
 q.box({0,ht+.06f,0},{wd*.96f,.065f,.27f},punch>.14f?6:2,2*punch);
 for(int l=0;l<5;l++)q.box({wd*.2f,ht-.14f-l*.044f,.12f},{wd*(.21f+.24f*rnd(l+j)),.018f,.035f},l==0?6:1,punch);
 for(int l=-1;l<=1;l++)q.box({l*.22f*wd,-.46f,.02f},{.017f,1.22f,.022f},l?2:10);
}
#include "fork.h"
#include "scoreway.h"
void solo(){
 if(score.shots[id].t<98.3f){
   recital=true;
   if(t<90.55f)orchestra();
   else forks();
   return;
 }
 scoreway();
}
