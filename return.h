void avenue(){
 F r=t-115.844f;
 F a=stroke('P',.066f),low=stroke('U',.103f);
 F opening=ramp(115.62f,119.51f);
 F lens=interval(118.71f,120.54f,131.47f,132.65f);
 F sep=ramp(125.22f,127.86f);
 F ease=interval(121.79f,124.55f,125.94f,129.06f);
 F look=.053f*sinf(.63f*r);
 F speed=2.61f;
 F movement=r*speed;
 // The focus is always down the lane, with just enough off-axis drift to see the return on the far facade.
 cam(look,.023f+.04f*cosf(.57f*r),9.52f+.42f*cosf(.8f*r),.042f*sinf(.81f*r),
 {.22f*sinf(.61f*r),.01f,-3.12f},58-8*opening+3*ease);
 light=.88f-.865f*interval(119.38f,123.63f,126.53f,130.57f);
 exposure=.819f;fog=.061f;doff=1.4f;lamp={-5.8f,4.9f,4.6f};bloom=.66f;wide=42;
 F rhythm=stroke('K',.138f);
 pa.glass={lens,sep,.247f+.049f*ease+.018f*rhythm,a};
 const F floorY=-2.22f;
 // Pitch changes select an inlay on the floor. Both banks are stationary in the city, not sounding keys.
 F phase=1.05f;
 for(int j=0;j<43;j++){
 int id=int(floorf(movement/phase))+j;
 F z=7.39f+movement-phase*id;

 F lag=.036f*max(0.f,5.6f-z);
 F now=t-lag;
 auto pulse=[&](char ch,F speed){
 const auto&tr=score.tr[ch];const auto&e=tr.a[tr.at(now)];
 return e.w*expf(-(now-e.t)*speed);
 };
 F p=pulse('P',10),left=pulse('U',6.5f);
 F width=4.28f+.17f*cosf(.34f*id);
 F band=width-.14f;
 box({0,floorY-.09f,z},{10,.174f,phase-.024f},(id%8==0)?9:1,.0f,0);
 for(int sign:{-1,1}){
 F l=sign>0?p:left;
 F wall=width+.31f*cosf(.56f*id+sign)+ramp(130.52f,132.96f)*7.61f;
 F height=4.98f+4.34f*rnd(id*713+87*sign)+1.21f*sinf(id*.65f);
 F x=sign*wall;
 auto b=move({x,floorY,z});
 int mat=(id+(sign>0?3:1))%7;
 mat=mat==0?4:mat==1||mat==5?2:mat==3?0:9;
 b.box({sign*.55f,height*.5f,0},{1.07f,height,phase-.078f},mat,.015f,0,.042f);
 b.box({-sign*.042f,height*.5f,.06f},{.086f,height-.19f,.54f},mat==4?1:mat==0?9:1,l*.11f,0);
 b.box({-sign*.114f,height*.5f,.33f},{.048f,height-.04f,.084f},l>.11f?6:2,1.51f*l);
 b.box({-sign*.096f,height*.5f,.022f},{.026f,height-.26f,.044f},5,.08f+l*.5f);
 b.box({sign*.49f,height-.04f,0},{1.28f,.122f,.96f},11);
 for(int l0=0;l0<4;l0++){
 F y=.42f+1.09f*l0;
 b.box({-sign*.162f,y,.021f},{.028f,.021f,.83f},l0==1?2:9);
 }
 for(int out=0;out<2;out++){
 F farheight=height+1.22f+2.31f*rnd(id+sign*13+37*out);
 b.box({sign*(2.22f+2.24f*out),farheight*.5f,.038f},{1.84f,farheight,.96f},out==1?9:11,.0f,0);
 }
 // Reflected highlight on the runway, restricted to the time of the local strike.
 box({sign*3.68f,floorY+.004f,z},{.17f,.013f,phase-.023f},l>.16f?6:2,l);
 box({sign*2.98f,floorY+.013f,z},{.03f,.012f,phase-.022f},6,.17f+ba*.51f);
 box({sign*2.64f,floorY+.005f,z},{.134f,.017f,phase-.024f},4,.49f*ba);
 }
 F pitch=phrase('P',now,.134f);
 F x=clamp((pitch-66)*.167f,-2.18f,2.18f);
 box({x,floorY+.034f,z},{.161f,.023f,.894f},p>.32f?7:5,p*1.76f);
 if(p>.18f)box({x,floorY+.048f,z+.45f},{.51f*p,.017f,.068f},6,p);
 for(int m=-2;m<3;m++)box({m*1.04f,floorY+.006f,z},{.016f,.013f,phase-.028f},9);
 }
 for(int s:{-1,1}){
 for(int j=0;j<6;j++){
 F d=1.67f+j*.11f;
 F intensity=(j%3?.54f:.14f)*ba;
 box({s*d,floorY+.052f+j*.005f,-12},{.031f,.022f,38},j%2?5:2,intensity);
 }}
 F snare=stroke('N',.072f)*(1-ramp(130.39f,131.69f));
 box({0,floorY+.102f,-8.72f+11.4f*snare},{7.78f,.022f,.091f*snare},7,2.22f*snare);
 // Beyond the facades, the first note reappears in the last aperture.
 F sunY=1.42f+.72f*opening+.17f*sinf(r*.84f);
 Basis farEnd=move({0,sunY,-22.4f});
 for(int j=0;j<84;j++){
 F v=(j-41.5f)/42.f;
 F w=2*sqrtf(1-v*v)*((1.36f-.44f*sep)+.09f*low);
 farEnd.box({0,v*(1.36f-.44f*sep+.09f*low),0},{w,.0365f,.021f},7,.66f+.68f*a);
 }
 for(int j=0;j<9;j++){
 auto disc=farEnd.move({0,0,.08f});
 circle(disc,1.68f-.29f*sep+j*.25f,.038f,.042f,j%3?2:6,.31f+1.32f*a,104);
 }
 for(int j=0;j<86;j++){
 F x=(j-43)*.193f;
 F y=.78f+1.67f*rnd(j*81)+.61f*cosf(x*1.48f);
 box({x,-2.21f+.5f*y,-21.72f},{.172f,y,.09f},j%4==0?9:1);
 }
 for(int j=-28;j<=28;j++)box({j*.084f,-2.04f,-13.76f},{.043f,.066f,.08f},j%5?2:6,a);

}
void stream(){
 F r=t-134.31f;
 F lead=stroke('P',.097f);
 F swing=interval(135.58f,138.72f,140.33f,143.81f);
 F dusk=ramp(140.2f,144.83f);
 light=.83f-.825f*dusk;exposure=.807f;bloom=.68f;
 lamp={-5,6,3};
 cam(-.35f+.72f*smooth(r/10.9f),.29f+.19f*sinf(r*.93f),14.47f-2.69f*swing,
 -.12f+.32f*sinf(.72f*r),{.4f*sinf(.81f*r),.18f,0});
 // Two independently articulated layers of a suspended music roll. No vertical pistons.
 auto pitchcurve=[&](F when,char ch){
 const auto& tr=score.tr[ch];int key=tr.at(when+1.32f);
 F y=0,w=.017f;
 for(int j=0;j<36;j++){
 const auto&e=tr.a[key-j];F dt=when-e.t;
 if(dt>1.6f)break;
 F a=expf(-dt*dt*(ch=='P'?10.2f:6.7f))*max(.15f,e.w);
 y+=a*(e.p-(ch=='P'?67:43));w+=a;
 }
 return y/w;
 };
 for(int side:{-1,1}){
 char voice=side>0?'P':'U';

 F width=side>0?.097f:.089f;
 int lanes=side>0?17:13;
 auto centre=[&](F x){
 F phi=x*.693f-r*.86f;
 F tr=t-(4.18f-x)/4.62f;
 F message=pitchcurve(tr,voice);
 return V{x,.31f+1.19f*side*sinf(phi)+.042f*message,1.27f*side*cosf(phi)};
 };
 V last[20];
 for(int i=0;i<=226;i++){
 F x=-10.16f+i*.09f;
 F stamp=t-(4.18f-x)/4.62f;
 F theta=x*.693f-r*.86f;
 V p=centre(x);
 V axis=V{0,cosf(theta+.18f),-sinf(theta+.18f)};

 auto& track=score.tr[voice];F amp=0;
 int q=track.at(stamp+.49f);
 for(int ii=0;ii<13;ii++){
 auto e=track.a[q-ii];F dt=stamp-e.t;if(dt>.82f)break;
 amp=max(amp,e.w*expf(-dt*dt*28.f));
 }

 for(int j=0;j<lanes;j++){
 F loc=(j-(lanes-1)*.5f);
 V q=p+axis*(loc*width*(.72f+.28f*amp));
 bool edge=j==0||j==lanes-1;
 int mat=side>0?(edge?1:j%5==0?4:j%2?9:1):(edge?4:j%4?2:3);
 F low=subAt((10.17f+x)*.048f);
 F d=edge?.055f+.081f*low:(j%5==0?.051f:.027f);
 if(edge&&low>.56f)mat=4;
 if(i){
  V a=last[j];
  rod(a,q,d,mat,edge?.68f*low:.056f);
  if(j==1||j==lanes-2)rod(a,q,.033f,side<0?6:4,.31f*amp);
 }
 last[j]=q;
 }
 if(i>0&&i%3==0){
 F w=(lanes-1)*.5f*width*(.72f+.28f*amp);
 rod(p-axis*w,p+axis*w,.022f,side>0?2:1);
 }
 }
 for(int j=0;j<34;j++){
 auto e=hit(voice,j);F dt=t-e.t;
 if(dt>3.56f)break;
 F x=4.18f-dt*4.62f;
 F theta=x*.693f-r*.86f;
 F half=(lanes-1)*.5f*width*.97f;
 V u={0,cosf(theta+.18f),-sinf(theta+.18f)};
 V p=centre(x);
 F energy=amp(voice,.27f,j);
 F start=smooth(dt/.061f),size=min(.26f,e.d*.77f);
 V normal=unit(cross(X,u));Basis q{p,X,u,normal};
 q.box({0,0,0},{size,2.02f*half*start,.106f},side>0?11:1,.08f);
 q.box({0,0,0},{.054f,2.11f*half*start,.119f},side>0?7:6,1.15f*energy);
 for(int e:{-1,1})q.box({0,half*e,0},{size+.028f,.084f*start,.137f},4,.09f);

 }
 }

}
