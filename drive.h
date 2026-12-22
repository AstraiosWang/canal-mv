void rail(Basis p,F len,int count,F amp,int c=1){
 p.box({},{len,.18f,.22f},c,0,18);
 p.box({0,.116f,0},{len,.034f,.123f},2);
 p.box({0,-.07f,.121f},{len,.026f,.014f},6,amp*.78f);
 for(int j=0;j<count;j++){
 F x=len*((j+.5f)/count-.5f);
 p.box({x,.021f,.12f},{.016f,j%4?.062f:.119f,.019f},j%4?2:3);
 if(j%8==0)p.box({x,0,0},{.13f,.35f,.31f},10);
 }
}
void chords(){
 bool tunnel=sec=='G';
 F r=u-.5f,m=tunnel?t-149.077f:t-60.46f;
 auto strike=[&](char ch,F when,F decay){
 auto&tr=score.tr[ch];int at=tr.at(when+.044f);F result=0;
 for(int i=0;i<5;i++){
 auto e=tr.a[at-i];F a=when-e.t;
 result=max(result,e.w*smooth((a+.044f)/.069f)*expf(-max(0.f,a-.025f)/decay));}
 return result;
 };
 F str=strike('C',t,.15f),response=strike('M',t,.145f);
 k=strike('K',t,.116f)*.56f;
 light=tunnel?.003f:.01f;
 if(!tunnel&&(v==4||v==7))light=.72f;
 exposure=.85f;
 lamp={-6,6,1.5f};bloom=.9f;
 if(tunnel&&exterior()){
 // Index by source cue to let both lenses run into each transition.
 F sn=stroke('N',.064f),hat=stroke('H',.039f);
 k*=.42f;g*=.24f;n=0;
 exposure=.781f;lamp={-4,6,3};bloom=.72f;doff=6.2f;
 if(score.shots[id].t<164.86f){
   // Fifteen hollow square frames. Opposite sides take the two phrases.
   // The bass raises each successive floor without crossing the next.
   F p=t-152.77f,a=ramp(152.34f,155.84f),b=ramp(155.68f,159.54f),c=ramp(158.84f,161.78f);
   auto flight=[](F u){return u+.057f*sinf(2*PI*u);};
   F immersive=1-flight(interval(150.74f,154.02f,159.37f,162.99f));
   F twist=.04f+.119f*a-.26f*b+.204f*c+.163f*immersive;
   F iris=interval(153.44f,156.14f,158.51f,161.41f);
   light=.004f+.47f*iris;
   cam(-.54f+.23f*p,1.405f-1.16f*a-.16f*b+1.33f*c,
    14.42f+3.05f*a-5.43f*b+2.89f*c,-.38f+.45f*a+.23f*b-.5f*c,
    {0,.25f-.56f*b+.31f*c,0},37);
   // A single rig. Pull above the last frame, bank across the
   // exterior and dive back along the same optical axis.
   F out=flight(interval(150.77f,153.96f,159.21f,162.96f));
   F depth=2.93f+.74f*cosf(p*1.29f);
   cam(yaw,mixF(1.565f,pitch,out),mixF(depth,dist,out),
      mixF(-.33f+.28f*sinf(p*1.22f),roll,out),
      mixV({0,0,0},target,out),mixF(72.f,37.f,out));
   for(int j=-7;j<=7;j++){
    F tap=(7-j)*.047f;
    F ch=strike('C',t-tap,.26f),ans=strike('M',t-.658f+tap,.208f);
    F bass=strike('B',t-.51f+.77f*tap,.21f);
    F x=1.784f*iris*sinf(.37f*j-.91f*p);
    F y=j*(.37f+.116f*iris+immersive*1.36f)+.051f*bass+immersive*.39f*sinf(p*1.62f),z=.76f*iris*cosf(.36f*j-.81f*p);
    auto floor=move({x,y,z}).turn(0,.28f*p+twist*j);
    F radius=2.85f+.55f*immersive+.51f*cosf(j*.46f-p*1.32f)*iris+.25f*bass;
    for(int h=0;h<4;h++){
      bool even=h%2==0;
      F fire=even?ch:ans;
      auto edge=floor.turn(0,h*PI*.5f).move({0,0,radius});
      edge.box({0,0,-.039f},{2*radius-.23f,.19f,.18f},19);
      for(int d=-8;d<=8;d++){
       F f=d/8.f,wd=(radius-.169f)/8.5f,load=fire*(1-f*f);
       F size=.26f+immersive*.48f+(.28f+.14f*cosf(.44f*d+.71f*j+p))*iris+.91f*load;
       auto tile=edge.move({d*wd,0,.051f-.74f*immersive*load});
       if(immersive>.002f){
         tile.box({0,0,-.34f*immersive},{wd*.93f,.53f*immersive,.68f*immersive},d%4?19:21,.04f*fire);
         tile.box({0,.21f*immersive,-.697f*immersive},{wd*.85f,.073f*immersive,.032f*immersive},even?15:16,.164f+fire*1.55f);
         tile.box({0,.273f*immersive,-.337f*immersive},{wd*.53f,.02f*immersive,.64f*immersive},d%3?20:21,.51f*bass);
       }
       tile.box({0,0,size*.5f},{wd*.94f,.197f+.26f*immersive,size},(j+7)%5==0?21:(j+d)%7?13:20,.08f*load);
       tile.box({0,-.055f,size+.015f},{wd*.94f,.079f,.03f},19);
       tile.box({0,.049f,size+.016f},{wd*.91f,.099f,.032f},even?15:load>.18f?23:21,.16f+load*1.83f);
       tile.box({0,.105f,size*.48f},{wd*.41f,.012f,size*.78f},(j+7)%5?20:15,.1f+hat*.45f);
      }
      edge.box({radius-.045f,0,-.045f},{.137f,.223f,.137f},sn>.35f?23:20,sn*1.51f);
    }
   }
   return;
 }
 // Take the return phrase off the vanishing axis. Paired ranks of vanes
 // trace the rim of a saddle. All parts stay within their angular sector.
 F p=t-164.866f,tilt=ramp(164.46f,168.18f),rise=ramp(168.04f,171.14f),turnback=ramp(171.02f,174.89f);
 F gather=ramp(174.24f,176.56f),close=interval(169.33f,170.91f,171.15f,173.14f);
 light=.003f+.105f*turnback*(1-gather);
 F yaw=.31f-.95f*tilt+.64f*rise+.83f*turnback-.58f*gather;
 F pitch=.11f+.44f*tilt+.56f*rise-.83f*turnback-.16f*gather;
 cam(yaw,pitch,16.39f-2.94f*tilt-4.19f*close+2.67f*turnback,.19f*p-.18f,
   {1.71f*close,1.71f*close,0},37.5f);
 for(int i=0;i<108;i++){
  F angle=2*PI*i/108.f;
  F phi=angle+.36f*p;
  F a=sin(2*angle-.42f*p),b=cos(3*angle+.47f*p);
  F lag=(1-cos(angle))*.42f;
  F bass=strike('B',t-lag*.49f,.17f);
  F radius=2.96f+.42f*a+.36f*b+.33f*bass;
  F z=(1.62f*a+.58f*b)*(.47f+.53f*tilt)*(1-.82f*gather);
  auto base=turn(phi).move({0,0,z});
  for(int j:{-1,1}){
   F pulse=j>0?strike('C',t-lag,.213f):strike('M',t-.84f+lag,.253f);
   F energy=stroke('K',.067f);
   F length=(1.25f+.37f*cos(5*angle+p)+.72f*pulse+.39f*energy)*(1-.23f*gather);
   F slope=.58f*a+.26f*b+.26f*sin(angle+p*1.5f);
   auto arm=base.move({radius,0,0}).turn(0,slope).move({0,0,j*(.205f+.336f*rise*(1-gather))});
   F wid=.097f;
   arm.box({length*.43f,0,0},{length*1.14f,wid,.165f},j>0?13:21,.17f*pulse);
   arm.box({length*.48f,0,j*.105f},{length*.92f,wid*.58f,.043f},j>0?20:15,.18f+.63f*pulse);
   arm.box({length+.065f,0,0},{.13f,wid,.17f},j>0?16:pulse>.21f?23:20,.25f+2.21f*pulse);
   arm.box({-.23f,0,0},{.299f,.079f,.129f},19);
   arm.box({-.375f,0,0},{.042f,.082f,.14f},i%6?15:23,sn*1.66f);
   arm.box({length*.4f,0,j*.167f},{length*.74f,.032f,.073f},i%6==0?21:20,.38f*hat);
  }
 }
 return;
 }
 if(tunnel){
 // Reprise viewed along the shared axis. Cells arriving at the front are rhythmically relit.
 wide=31;fog=.26f;
 F accent=interval(161.35f,161.76f,163.76f,164.29f);
 F step=2.86f;
 F phase=m*3.095f;
 cam(.02f+.15f*r,.074f*sinf(m),8.7f+.7f*u, v*.38f+r*.53f,{0,0,-3.5f},64);
 if(v==6||v==4)cam(.14f+.16f*r,-.15f,7.6f,.46f+.36f*u,{.67f,.38f,-3},59);

 for(int i=0;i<14;i++){
 int cell=int(phase/step)+i;
 F z=5+phase-step*cell;F rot=cell*.223f+.19f*m;
 F depth=5-z;
 Basis p=move({0,0,z}).turn(rot);
 F time=t-depth*.054f;
 F val=strike('C',time,.235f);
 for(int s=0;s<4;s++){
 bool reply=s%2==0;
 F pulse=reply?response:val;
 F low=subAt(depth*.033f);
 F bassHit=strike('K',t-max(0.f,depth)*.026f,.106f);

 F clearance=smooth((depth+1.42f)/5.6f);
 F radius=4.43f-(.32f+.68f*clearance)*(.76f*accent*bassHit+(reply?.77f:.97f)*pulse+.36f*k);
 F halfSide=min(4.02f,radius-.11f);
 F scaleSide=halfSide/4.02f;
 Basis side=p.turn(PI*.5f*s).move({0,radius,0});
 for(int j:{-1,1}){
 F span=(low*2.89f+.023f)*scaleSide;
 side.box({j*(3.94f*scaleSide-.5f*span),.34f,.014f},{span,.14f,.1f},4,low*.67f);
 side.box({j*(3.94f*scaleSide-span),.34f,.04f},{.083f,.176f,.116f},6,low*1.41f);
 }
 if(accent>.01f){
 F hit=accent*bassHit;
 for(int l=0;l<4;l++)side.box({0,.36f,-.91f-.256f*l},{8.1f*scaleSide,.088f*accent,.067f},4,hit*3.2f);
 }
 side.box({0,.37f,-.35f},{radius*2+.73f,.49f,.59f},1,0,9);
 side.box({0,.06f,-.24f},{radius*2,.045f,.18f},6,.5f+1.42f*pulse);
 for(int j=-8;j<=8;j++){
 F lift=min(1.22f, (1.4f+cosf(j*.76f+cell*1.2f))*pulse*.54f)*(.42f+.58f*clearance)*(1-.77f*powf(abs(j)/8.f,3));
 Basis thin=side.move({j*.43f*scaleSide,-lift*.5f,.06f}).turn(0,.32f*val,.044f*j);
 thin.box({0,0,0},{.39f*scaleSide,.28f+lift,1.2f},j%4==0?4:(cell+s+j)%3?2:10,0,11);
 thin.box({0,-.11f-lift*.5f,.67f},{.32f*scaleSide,.064f,.07f},pulse>.46f&&reply?7:6,pulse*2);
 if(j%2==0)thin.box({0,-.12f-lift*.5f,-.89f},{.07f,.09f,1.57f},9);
 }}}

 motes(861,12,21,str*.74f);return;
 }
}
#include "answer.h"
