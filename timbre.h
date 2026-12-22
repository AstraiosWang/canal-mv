// Melodic gestures. In each cue the same two inputs, P (upper) and U (lower),
// retain the transcription's pitch and timing, including rests.
F phrase(char ch,F when,F bend=.079f){
 auto&tr=score.tr[ch];int i=tr.at(when);
 if(i<48)return ch=='P'?58.f:43.f;
 const auto&a=tr.a[i];if(i+1>=tr.a.size())return F(a.p);
 auto&b=tr.a[i+1];F wind=min((b.t-a.t)*.74f,bend);
 return mixF(a.p,b.p,smooth(1+(when-b.t)/wind));
}
void circle(Basis b,F r,F w,F thick,int mat,F energy,int count=96,F from=0,F span=2*PI){
 F l=span/count;
 for(int j=0;j<count;j++){
 auto part=b.turn(from+(j+.5f)*l);
 part.box({r,0,0},{w,2*(r+w*.24f)*tanf(l*.5f)*1.008f,thick},mat,energy,0,0);
 }}
void jewel(Basis b,F r,F a){
 // Faceted enamel stud with inset light.
 if(r<.002f)return;
 for(int j=0;j<54;j++){
 F u=(j-26.5f)*2/54,rad=sqrtf(1-u*u);
 b.box({0,r*u,0},{2*r*rad,2.01f*r/54,r*.42f*rad},7,.27f+.71f*a,0,0);
 }
 circle(b,r*.98f,.012f,.045f,8,.12f,54);
 circle(b,r*1.28f,.029f,.032f,1,0,36);
}
void strip(Basis b,V p,V q,F w,F d,int mat,F e=0){
 if(w<.0008f||mag(q-p)<.0004f)return;
 V f=unit(q-p),up=unit(cross(Z,f)),n=cross(f,up);
 Basis along{b.at((p+q)*.5f),b.dir(f),b.dir(up),b.dir(n)};
 along.box({},{mag(q-p)+min(.012f,.2f*w),w,d},mat,e,0,0);
}
void drawline(bool opening){
 F s=t-(opening?.4475f:38.31f);
 F run=opening?.4475f:37.6f;
 F factor=opening?2.06f:2.63f;
 F showing=opening?ramp(.423f,.53f):1;
 F x0=opening?-4.95f:2.94f;
 F current=opening?x0+max(0.f,s)*factor:x0;
 F p=stroke('P',.049f);
 light=opening?.89f:.008f+.83f*ramp(40.38f,44.65f);
 lamp={-4.8f,5.6f,3.85f};exposure=.84f;
 if(opening)cam(-.52f+.108f*s,.57f-.083f*s,6.37f+6.94f*ramp(.67f,4.16f),-.096f+.021f*s,{-3.16f+3.26f*ramp(.44f,4.46f),-.69f+.91f*ramp(.62f,1.89f)-.27f*ramp(2.8f,4.57f),0});
 else cam(-.46f+.116f*s,.43f-.14f*sinf(.79f*s),12.79f-1.97f*sinf(s*.81f),.16f*cosf(.61f*s),{0,.36f,0});
 F roll=stroke('N',.086f)*interval(45.1f,45.22f,45.47f,45.97f);
 if(roll>.001f)for(int j=0;j<48;j++){
 F x=(j-24)*.24f;
 F h=roll*(.24f+.62f*cosf(x*.86f+t*21));
 box({x,-.77f+h*.32f,0},{.031f,abs(h),.03f},j%7?4:7,roll);
 }
 F reach=opening?max(0.f,t-run):4.77f;
 F start=opening?run:t-reach;
 auto pos=[&](F when,char c,F lag){
 F pitch=phrase(c,when-lag,.097f);
 F y=c=='P'?(pitch-66)*.128f:(pitch-43)*.078f-1.72f;
 return V{current+(when-t)*factor,y,c=='P'?.25f:-.13f};
 };
 // A score written from left to right. A second, recessed path sustains the lower voicing.
 for(char c:string("UP")){
 bool hi=c=='P';
 for(int h=0;h<(hi&&!opening?3:1);h++){
 F lag=h*.231f;
 V a=pos(start,c,lag);
 for(int i=1;i<=680;i++){
 F when=start+reach*i/680;V b=pos(when,c,lag);
 F alpha=(opening?showing:smooth(F(i)/120))*(h?1-ramp(43.77f,45.23f):1);
 F dep=h*-.47f;
 V off{0,h*-.144f,dep};
 strip(*this,a+off,b+off,(h?.024f:hi?.068f:.036f)*alpha,h?.026f:.08f,h?2:hi?4:1);
 if(!h&&hi){
  strip(*this,a+Y*.116f,b+Y*.116f,.015f*alpha,.019f,light>.36f?1:2);
  strip(*this,a-Z*.072f,b-Z*.072f,.16f*alpha,.038f,11);
 }
 a=b;
 }}}
 for(int j=0;j<43;j++){
 auto e=hit('P',j);if(e.t<start)break;
 V pt=pos(e.t,'P',0);F age=t-e.t;
 F appear=smooth(age/.073f)*smooth((e.t-start+.31f)/.37f);
 F l=.14f+.16f*e.w;
 auto stamp=move(pt);
 stamp.box({0,0,.067f},{.118f,.118f*appear,.075f},j==0?8:1);
 stamp.box({0,-l*.5f-.08f,-.01f},{.018f,l*appear,.034f},1);
 for(int u=0;u<1;u++)stamp.box({.068f*u,-l-.12f,.03f},{.026f,(u==0?.19f:.072f)*appear,.03f},u==0?4:9);
 if(e.w>.88f&&age<.72f)circle(stamp.move({0,0,.119f}),.135f+.22f*min(1.f,age*1.85f),.018f*appear*(1-smooth((age-.42f)/.3f)),.024f,light>.34f?9:2,.13f,48);
 }
 V tip=pos(t,'P',0);
 jewel(move(tip+Z*.21f),(.158f+.088f*p)*showing,p);
 if(!opening){
 // Three branches emerge from the moving pen, then reduce to the harp's line.
 for(int j=-1;j<=1;j++){
 F d=1+stroke('U')*.26f;
 auto knot=tip-Z*.04f;
 for(int l=1;l<=74;l++){
 F f=l/74.f;
 V next=tip+V{5*f,j*1.38f*smooth(f*2)*d,-.04f-.64f*f};
 strip(*this,knot,next,j==0?.047f:.023f,.041f,j==0?4:2);knot=next;
 }}
 for(int j=0;j<16;j++){
 auto e=hit('B',j);F x=5.3f-(t-e.t)*3.17f;if(x< -10)break;
 F len=clamp(e.d*2.98f,.178f,2.41f);
 F y=-2.41f+.024f*(e.p-32);
 box({x+len*.5f,y,-.24f},{len,.035f+.071f*e.w,.06f},4,.42f*e.w);
 box({x,y+.078f,-.24f},{.037f,.18f,.034f},j?1:7,e.w);
 }
 }
 // Recessed datum. Only becomes visible on the opening pickup.
 if(opening)box({-4.02f,-2.26f,-.25f},{1.94f*showing+.001f,.016f,.015f},9);
}
void channel(){
 // A moving bank of folded reeds. Sound flows from each real attack
 // towards the left. Every leaf rotates inside a separate x interval.
 F s=t-23.542f, sweep=ramp(23.14f,26.13f),dip=ramp(25.53f,28.82f);
 F bass=stroke('B',.134f),sn=stroke('N',.071f);
 light=.657f*powf(1-ramp(24.96f,28.47f),2)+.003f;
 lamp={-4.f+3.f*sweep,5,3};bloom=.74f;doff=7.6f;exposure=.764f;
 cam(-.54f+.85f*sweep-.63f*dip,.39f-.44f*sweep-.31f*dip,
  11.56f+1.92f*sweep-1.63f*dip,.109f-.26f*sweep+.29f*dip,{.35f-.68f*dip,0,0});
 F q=3.25f*s;
 F angle=.27f+.41f*cosf(s*.88f);
 for(int side:{-1,1}){
  char ch=side==1?'P':'U';
  auto& tr=score.tr[ch];
  for(int j=-38;j<=38;j++){
   F x=.209f*j;
   F wave=.59f*sinf(.694f*x-s*1.82f)+.183f*sinf(.398f*x+.84f*s);
   F radius=.34f+.19f*cosf(x*.96f-s*1.32f)+.19f*bass;
   F strength=0,ring=0,pitch=0;
   int at=tr.at(t+.114f);
   for(int i=0;i<18;i++){
     auto e=tr.a[at-i];F dt=t-e.t;if(dt>2.35f)break;
     F d=(x-.167f*(e.p-(side>0?67:43))+dt*3.46f);
     F hold=.239f+e.d*1.07f;
     F envelope=smooth((dt+.062f)/.108f)*(1-smooth((dt-e.d)/1.09f));
     F power=expf(-d*d/(hold*hold))*envelope;
     if(power>strength){strength=power;pitch=e.w;}
     ring=max(ring,power*smooth(dt/.052f));
   }
   F press=strength*(.49f+.71f*pitch);
   F theta=.71f*angle+.34f*sinf(.58f*x+s*.64f)+.18f*press;
   auto b=move({x,wave,.52f*cosf(.71f*x+s*.91f)}).turn(0,0,theta);
   auto root=b.move({0,side*(radius+4.81f*ramp(27.19f,29.59f)),0});
   F h=(side>0?1.68f:1.17f)+.56f*cosf(x*.71f+.94f*s+side*.64f)+.61f*press;
   int col=side>0?23:16;
   root.box({},{.19f,.13f,.571f},19);
   root.box({0,0,.301f},{.171f,.086f,.031f},15,.29f+sn+1.83f*ring);
   for(int lane:{-1,1}){
    auto arm=root.move({0,0,.183f*lane}).turn(0,0,lane*side*(.122f+.36f*press+.13f*cosf(.34f*x+s)));
    F len=h*(lane>0?.812f:1.f);
    arm.box({0,side*len*.5f,0},{.171f,len,.178f},lane==1?(side>0?13:21):20,0,0,.022f);
    arm.box({0,side*len*.49f,.092f},{.088f,len*.907f,.012f},lane==1?19:21);
    arm.box({0,side*len*.50f,.103f},{.055f,len*.898f*ring,.011f},col,ring*1.99f);
    arm.box({0,side*len,0},{.181f,.102f,.196f},19);
    arm.box({0,side*(len+.069f),0},{.156f,.034f,.18f},15,.235f+1.26f*ring);
   }
   F lng=h*(.55f+.68f*press);
   root.box({0,side*lng*.5f,0},{.101f,lng,.082f},21);
   root.box({0,side*lng,0},{.124f,.067f,.107f},16,.35f+1.7f*ring);
  }
 }
}
void resonators(){
 F s=t-30.925f,p=stroke('P',.07f),u=stroke('U',.12f);
 light=.002f;exposure=.78f;bloom=.77f;lamp={-4,4,3};
 F split=ramp(30.83f,32.56f);
 F approach=interval(31.64f,34.43f,35.61f,38.26f);
 cam(.26f*sinf(.68f*s-.31f)*split,.16f*cosf(.83f*s)*split,14.14f-2.11f*approach,.139f*cosf(.74f*s)*split);
 for(int sign:{-1,1}){
 char ch=sign>0?'P':'U';
 F amp=sign>0?p:u;
 F ease=ramp(37.22f,39.22f);F x=split*sign*(2.98f-1.62f*approach+.093f*amp+6.43f*ease);
 Basis plate=move({x,split*(.39f+.19f*sign*sinf(.98f*s)),sign*.85f}).turn(sign*.12f*s,1.17f*sign*ease+split*(.12f*sign+.12f*cosf(.87f*s)),split*.165f*sinf(.58f*s));
 // Each onset propagates over the fixed grooves as a wave of light.
 for(int j=0;j<30;j++){
 F r=.35f+.082f*j;
 F val=0;
 for(int l=0;l<9;l++){
 auto e=hit(ch,l);F dt=t-e.t;if(dt>.98f)break;
 F diff=(r-.29f-dt*(3.44f+.053f*(e.p-(ch=='P'?55:33))));
 val=max(val,e.w*expf(-diff*diff*42)*smooth(dt/.062f));
 }
 circle(plate.move({0,0,.054f*val}),r,.019f+.016f*val,.036f,val>.16f?6:j%6==0?4:sign>0?2:9,val*1.51f,144);
 }
 circle(plate,2.843f,.109f,.141f,1,.1f,180);
 circle(plate,2.901f,.021f,.046f,11,0,180);
 for(int j=0;j<90;j++){
 F a=j*2*PI/90;
 auto b=plate.turn(a+sign*s*.19f);
 b.box({3.023f,0,0},{j%5==0?.175f:.073f,.026f,.03f},j%5==0?3:9);
 }
 for(int j=0;j<72;j++){
 F a=subAt(j*.013f),rad=3.21f+.097f*a;
 auto tooth=plate.turn(-PI*.96f+j*PI*.92f/72);
 tooth.box({rad,0,.032f},{.04f+.21f*a,.083f,.1f},a>.62f?6:4,a*.8f);
 }
 F cursor=(phrase(ch,t,.13f)-(ch=='P'?66:43))*.221f;
 circle(plate.move({0,0,.18f}),2.84f,.051f,.074f,6,.9f+amp,47,cursor-.37f,.74f);
 if(sign==1)jewel(plate.turn(cursor).move({2.85f,0,.256f}),.125f+.052f*amp,amp);
 else circle(plate,.257f+.11f*amp,.044f,.07f,6,.2f+amp,60);
 }

}
#include "return.h"
