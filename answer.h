// The low voice has its own path below the active lanes; even at full excursion the envelopes never meet.
void lowCable(F y,F z,F amp,F withdrawal=1){
 for(int i=0;i<9;i++){
 V prev{};
 for(int j=0;j<=154;j++){
 F x=(j-77)*.155f;
 F a=score.power(t-.034f*(x+11.94f),0);
 F ang=.78f*x-2.51f*t;
 F f=i*PI*2/9+ang;
 F r=amp*(.13f+.18f*a);
 V p{x,y+amp*(.112f*sinf(ang)+.18f*a)+r*sinf(f),z+r*cosf(f)};
 F strength=smooth(ba*5)*withdrawal;
 if(j>0)rod(prev,p,(i%3==0?.021f:.049f)*strength,i%3==0?6:i%3==1?4:2,a*.84f);
 prev=p;
 }}
}
void trio(){
 F p=t-60.462f;
 F c=stroke('C',.089f),a=stroke('M',.082f);
 F tension=stroke('K',.11f);
 F angle=sinf(.262f*p-.59f);
 F alt=interval(73.45f,77.92f,82.32f,86.54f);
 F open=ramp(60.63f,61.49f);
 F detail=interval(65.83f,68.15f,70.35f,73.18f)+interval(80.41f,82.24f,84.87f,86.43f);
 F strike=interval(73.21f,73.66f,74.06f,75.18f)+interval(87.76f,88.16f,88.58f,89.94f);
 cam(-.39f*angle,.18f+.12f*cosf(.49f*p)+alt*.37f,14.64f-5.21f*detail-1.6f*alt-1.17f*strike-.21f*tension,
 -.077f+.11f*cosf(.34f*p)+.19f*alt,{-.54f*sinf(p*.58f)+.58f*detail,.07f+.66f*detail,.02f});
 lamp={-4.8f,5.23f,4.1f};light=.006f+.73f*interval(73.86f,76.07f,84.89f,87.87f);
 exposure=.824f;doff=3.8f;bloom=.71f;
 // Chord vanes, narrow reply keys and a recessed rhythm rail. All rotate about fixed pivots.
 for(int l=-1;l<=1;l++){
 bool top=l==1,mid=l==0;
 F cy=(mid?-.58f:top?1.03f:-1.54f)*(.44f+.56f*open);
 F railZ=-.64f*l;
 F pitchStep=mid?.524f:top?.423f:.487f;

 int count=top?27:25;
 F len=pitchStep*count;
 auto axis=move({0,cy,railZ});
 F kLevel=mid?c:top?a:tension;
 axis.box({0,-.087f,0},{len,.117f,.194f},1,0,16);
 axis.box({0,-.061f,.113f},{len,.015f,.012f},mid?2:9,kLevel*.44f);
 for(int i=0;i<count;i++){
 int ix=i-count/2;
 F x=ix*pitchStep;
 F y=.041f;
 F pitch=68+ix;
 F fall=response('C',pitch,1.31f,.048f,.163f,.44f);
 F val=mid?response('C',pitch,1.13f,.002f,.114f,.386f):top?response('M',pitch,1.01f,0,.087f,.34f):.58f*fall+.39f*tension;
 F w=pitchStep*(mid?.87f:top?.46f:.77f);
 F len=mid?1.22f:top?.84f:.48f;
 F sweep=.176f*cosf(.51f*x+.78f*p+l*.63f)+alt*.18f*sinf(1.17f*x-p*.58f);
 F hinge=mid?-.76f+.84f*val+.16f*c:top?-.62f+.62f*val:-.66f+.65f*val;
 F rise=mid?.17f*fall:.041f*val;
 F handoff=ramp(72.3f,76.2f);
 F arc=.24f*sinf(.72f*x+.69f*p+l*.17f)+.14f*cosf(.67f*x-.57f*p);
 rise+=handoff*arc*(mid?.65f:.43f);
 if(top)rise+=.62f*handoff*val;
 if(mid)hinge-=.13f*handoff;
 F ht=(len+rise)*(.015f+.985f*open);
 auto q=axis.move({x,y,0}).turn(0,0,hinge+sweep-.12f*alt);
 int mat=mid?11:top?2:9;
 q.box({0,ht*.5f,0},{w,ht,.127f},mat,val*.09f,mid?0:11);
 q.box({0,ht*.52f,.073f},{w*.87f,ht*.87f,.025f},mid?3:1);
 F paint=sat(val*1.4f);
 q.box({0,ht*(1-paint*.5f),.095f},{w*.88f,ht*paint,.016f},top?8:4,val*.27f);
 q.box({0,ht+.01f,0},{w*.88f,.021f,.147f},val>.14f?(top?7:6):2,val*2.62f);
 q.box({0,ht*.92f,.11f},{w*.65f,.018f,.011f},val>.14f?6:9,val*.64f);
 if(mid){
 q.box({0,.073f,.111f},{w*.63f,.027f,.012f},1);
 for(int z=0;z<3;z++)q.box({w*(.13f*z-.13f),.154f,.104f},{.012f,.056f,.01f},2);
 }
 // A travelling highlight records the three low strikes, without cutting the camera.
 for(int r=0;r<3;r++){
 auto e=hit('K',r);
 F d=t-e.t;
 if(d>.74f||d<0)continue;
 F pulse=smooth(d/.032f)*(1-smooth(d/.69f))*expf(-powf((x-(e.id%2?1:-1)*(d*21-5))*.98f,2));
 axis.box({x,-.101f,.131f},{w*.88f,.029f*pulse,.018f},6,2*pulse);
 }}
 }
 lowCable(-2.36f,.71f,.74f);
 // Snare is a single reflection on the rail.
 F glint=stroke('N',.068f);
 box({0,-1.62f,.69f},{12.14f*glint,.028f,.029f},7,1.28f*glint);
}
#include "strings.h"
