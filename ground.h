// Delays are measured along each instrument. Only the ribbon reprise retains the braid.
F subAt(F lag){
 F x=t-lag;auto& a=score.tr['B'];auto e=a.a[a.at(x)];
 return sat(.61f*score.power(x,0)+.39f*e.w*expf(-7*(x-e.t)));
}
void ground(Basis root,F size,int mode){
 if(t<15.58f||t>208.18f)return;
 F power=subAt(0),pick=amp('B',.165f);
 // Split-reed keyboard: the lower voice is a sequence of pivoted counterweights.
 if(mode==0||mode==4){
 for(int i=-34;i<=34;i++){
 F x=i*.204f,a=subAt((i+34)*.014f);
 F lag=amp('B',.18f);
 F d=mode==4?.2f*sin(.8f*x+1.6f*t):.04f;
 F step=mode==4?-.047f*floorf((i+2)*.25f):.0f;
 auto hinge=root.move({x,step+d,0}).turn(0,0,.27f+.97f*a);
 F len=size*(.32f+.74f*a);
 hinge.box({0,-len*.42f,0},{.165f,len,.139f},i%4?9:4,.11f*a);
 hinge.box({0,-len*.87f,.081f},{.157f,.068f,.053f},a>.53f?6:2,a*.97f);
 root.box({x,step+d+.048f,.014f},{.191f,.04f,.166f},i%4?2:11,power*.19f);
 if(i%4==0)root.disk({x,step+d,.12f},.047f,.045f,2);
 }
 return;
 }
 // Solo: folds and voids pick up the dominant material of each shot.
 if(mode==1){
 for(int j=0;j<96;j++){
 F u=2*PI*j/96;
 F a=subAt(.009f*j);
 auto h=root.turn(u-.54f*t);
 F r=1.51f-.37f*a;
 h.box({r,0,0},{.25f+.31f*a,.054f,.16f},j%6?4:2,.21f*a);
 h.box({r-.135f-.16f*a,0,.014f},{.046f,.057f,.146f},6,a*1.68f);
 }
 return;}
 if(mode==2){
 for(int i=-22;i<=22;i++){
 F a=subAt(.018f*(i+22));
 F ht=.11f+.76f*a;
 auto q=root.move({i*.32f,-.31f+.2f*a,0}).turn(.12f,0,.66f*a);
 q.box({0,0,0},{.28f,ht,.104f},i%2?4:9,.28f*a);
 q.box({0,ht*.5f,0},{.28f,.028f,.109f},6,1.32f*a);
 }
 return;}
 for(int i=0;i<12;i++){
 auto e=hit('B',i);F age=t-e.t;
 if(age>2.31f)break;
 F x=5.84f-age*5.9f,y=.036f*(e.p-33);
 F len=clamp(e.d*4.9f,.11f,2.1f);
 F w=(1-smooth((age-1.74f)/.53f))*e.w;
 for(int j=0;j<4;j++)
 root.box({x+.5f*len,y-j*.076f,.02f*j},{len,.041f*w,.086f},j?4:6,w*(j==0?1.28f:.47f));
 }
}
// The bass carrier below the cylinder is a driven timing belt, with no free-floating cable.
void rackDrive(F y,F z){
 auto rail=move({0,y,z});
 F a=subAt(0),spin=t*3.403392f;
 for(int s:{-1,1}){
 auto end=rail.move({s*5.96f,0,0}).turn(spin);
 end.disk({},.224f,.21f,9);
 end.disk({0,0,.108f},.169f,.03f,2);
 end.disk({0,0,.142f},.08f,.058f,4);
 for(int j=0;j<6;j++)end.turn(j*PI/3).box({.113f,0,.135f},{.063f,.035f,.034f},1);
 rail.box({0,s*.204f,0},{11.92f,.033f,.17f},1);
 }
 for(int i=0;i<80;i++){
 F u=fmodf((F)i*.149f+t*.6943f,11.92f);
 F x=u-5.96f,b=subAt(.043f*(x+5.96f));
 rail.box({x,.176f,.074f},{.114f,.1f,.091f},i%4?2:4,.31f*b);
 rail.box({-x,-.188f,.074f},{.115f,.073f,.09f},i%4?9:2);
 rail.box({x,-.069f+.081f*b,.101f},{.092f,.055f+.213f*b,.051f},b>.6f?6:4,b*1.27f);
 }
}
void relay(F inv,F out){
 // Mirrored sockets hand the low voice to the other side as the duet reverses.
 F y=-3.31f+.21f*out;
 F shrink=1-ramp(204.28f,206.26f);
 for(int side:{-1,1}){
 for(int i=0;i<35;i++){
 F x=(i+.5f)*.169f;
 F u=side>0?inv:1-inv;
 F lag=mixF(x,5.9f-x,u)*.087f;
 F a=subAt(lag)*(1-.97f*out);
 F h=.035f+.31f*a;
 auto q=move({side*x,y,0});q.y=q.y*shrink;
 q.box({0,-h*.5f,0},{.144f,h,.194f},i%6?9:2);
 q.box({0,-h,.122f},{.142f,.048f,.053f},4,.61f*a);
 q.box({0,.066f,.078f},{.16f,.019f,.042f},a>.51f?6:1,1.3f*a);
 }
 }
 for(int i=0;i<7;i++){
 auto e=hit('B',i);F u=(t-e.t)/.81f;if(u>=1)break;
 F a=e.w*sinf(u*PI)*(1-out)*shrink;
 F x=(u-.5f)*11.9f*(e.t<192.46f?-1.f:1.f);
 box({x,y+.126f,.155f},{.722f*a,.038f,.059f},6,1.37f*a);
 }
}
