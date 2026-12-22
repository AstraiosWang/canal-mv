struct Played{char c;F when,w,d;int pitch,lead;};
struct Motion{F light=0,travel=0,vib=0;};
void orchestra(){
 static const auto notes=[](){
 vector<Played> v;
 ifstream f("data/notes.dat");Played m;
 while(f>>m.c>>m.when>>m.w>>m.d>>m.pitch>>m.lead)v.push_back(m);
 if(v.size()<280)throw runtime_error("missing chord breakdown");
 return v;}();
 Motion cs[128]{},top[128]{},sub[128]{};
 F s=t-60.462f;
 F k1=stroke('K',.07f),sn=stroke('N',.049f),hat=stroke('H',.03f);
 F roll=t*1.702f;
 F act=ramp(60.26f,61.52f);
 F lift=interval(64.11f,66.36f,68.12f,70.63f);
 F unroll=interval(72.52f,74.76f,76.41f,78.92f);
 F open=interval(77.65f,80.34f,85.97f,88.21f);
 F spread=.62f*lift+1.19f*unroll+.9f*open;
 F rise=act*.96f+spread;
 F end=ramp(88.26f,90.13f);
 // A continuous lens move. Targets are written against the arrangement, not a clock loop.
 struct Shot{F t,yaw,pitch,dist,bank,x,y,z;};
 static const Shot cuts[]={
 {60.18f,-1.075f,.13f,6.2f,-.18f,-5.92f,0,.14f},
 {61.72f,-.61f,.21f,9.32f,-.113f,-2.43f,.18f,.34f},
 {63.81f,-.27f,.32f,15.2f,.05f,.12f,.19f,0},
 {65.41f,.12f,.16f,13.72f,.052f,.82f,.93f,0},
 {67.11f,.63f,.35f,8.81f,.21f,1.07f,2.13f,-.63f},
 {68.99f,.77f,.29f,11.42f,.15f,-.81f,.72f,0},
 {70.58f,.49f,.161f,10.68f,-.115f,1.6f,.46f,.14f},
 {71.37f,.27f,.264f,10.36f,-.119f,1.53f,.19f,.17f},
 {72.54f,-.095f,.21f,11.72f,-.10f,1.26f,.43f,.02f},
 {74.83f,-.45f,.42f,16.87f,.049f,.0f,.22f,0},
 {76.25f,-.34f,.73f,12.61f,.195f,1.21f,.38f,0},
 {78.76f,.094f,1.31f,13.74f,.21f,.56f,.16f,-.63f},
 {80.21f,.31f,.91f,10.01f,.12f,1.59f,.42f,-1.32f},
 {82.72f,.74f,.29f,11.32f,-.18f,1.35f,.68f,0},
 {84.44f,.43f,-.21f,11.21f,-.16f,.92f,-.71f,.16f},
 {85.98f,.22f,-.38f,9.61f,.096f,-.28f,-1.06f,.24f},
 {88.26f,-.28f,.13f,14.52f,.148f,-.25f,.55f,0},
 {90.16f,-.013f,.004f,17.34f,0,0,0,0}};
 int a=0;while(a+2<size(cuts)&&cuts[a+1].t<t)a++;
 auto sample=[&](F Shot::*it){
 auto p=cuts[max(0,a-1)],q=cuts[a],r=cuts[a+1],w=cuts[min(int(size(cuts))-1,a+2)];
 F d=r.t-q.t,u=sat((t-q.t)/d);
 F m=(r.*it-p.*it)/(r.t-p.t)*d,n=(w.*it-q.*it)/(w.t-q.t)*d;
 return mixF(q.*it,r.*it,smooth(u))+u*(1-u)*((1-u)*m-u*n)*.84f;
 };
 cam(sample(&Shot::yaw),sample(&Shot::pitch),sample(&Shot::dist),sample(&Shot::bank),{sample(&Shot::x),sample(&Shot::y),sample(&Shot::z)},36.2f);
 light=.002f+.46f*interval(73.17f,76.62f,80.65f,85.65f);
 lamp={-3.5f+4.61f*open,6.5f,3.5f};exposure=.738f;doff=5.42f;bloom=.72f;wide=21;
 // Each insert is a second exposure of the same playing mechanism.
 if(lens){
   F pull=interval(75.25f,76.56f,86.31f,87.93f);
   F p=t-75.23f;
   if(lens==1){
     cam(mixF(yaw,-.64f+.114f*p,pull),mixF(pitch,.48f+.17f*cosf(p*.76f),pull),
       mixF(dist,5.73f+.92f*sinf(p*.81f),pull),mixF(this->roll,-.10f+.14f*cosf(p*.62f),pull),
       mixV(target,{.67f-1.34f*cosf(p*.71f),.13f,.59f},pull),36.2f);
     doff+=pull*3;
   }
   if(lens==2){
     F p=t-77.91f;
     cam(.48f-.11f*p,.91f+.31f*open,5.86f+.91f*cosf(p),-.105f+.17f*sinf(p*.79f),
       {1.56f+1.13f*cosf(1.14f*p)-2.28f*interval(82.34f,83.75f,83.88f,84.68f),1.49f,-2.71f});
     doff=9.5f;
   }
   if(lens==3){
     F p=t-80.42f;
     cam(-.72f+.161f*p,-.31f+.091f*sinf(p),7.26f+1.64f*cosf(p*1.18f),.096f-.14f*cosf(p*.84f),
      {1.23f*sinf(p*1.66f),-2.08f,1.31f});
     doff=8.5f;
   }
 }
 for(auto e:notes){
 F dt=t-e.when;
 if(dt>1.02f||dt<-.143f)continue;
 Motion&m=e.c=='C'?cs[e.pitch]:e.c=='M'?top[e.pitch]:sub[e.pitch];
 F up=e.c=='B'?.046f:e.c=='M'?.062f:.093f;
 F acc=dt<0?smooth(1+dt/up):1-smooth(dt/(up*1.89f));
 F val=dt>=0?e.w*(.67f+.54f*expf(-dt*19))*(1-smooth((dt-.55f*e.d)/.31f)):0;
 m.travel=max(m.travel,acc*(.78f+.22f*e.w));
 m.light=max(m.light,val);
 m.vib+=val*sinf((63+e.pitch*.23f)*dt);
 }

 // Each lamina lives in its own pitch plane. An over-centre hinge opens the
 // folded steel spine; the other two voices retain their own pivot and timing.
 F unfurl=ramp(60.04f,63.14f),close=ramp(87.65f,90.19f);
 F flare=interval(72.66f,74.21f,74.64f,76.92f);
 F offset=.61f*lift+.84f*open+.97f*flare;
 F chord=stroke('C',.071f),motion=stroke('M',.067f);
 // Each string is tied to a resonator saddle below, and a second,
 // curved bridge behind the action. The reply voice plucks the string.
 F choir=interval(61.34f,63.16f,72.34f,75.19f);
 target.y+=.64f*choir;dist+=1.08f*choir;
 V lastA{},lastB{},lastC{},lastH{};

 for(int j=0;j<31;j++){
 int pitch=51+j;F x=(j-15)*.393f;
 auto m=cs[pitch],up=top[pitch];
 F mask=(.18f+.82f*unfurl)*(1-.64f*close);
 F curve=.56f*sinf(.62f*x+.32f*s)+.16f*cosf(.96f*x+.23f*s);
 F shift=.44f*cosf(.52f*x-.31f*s)+.27f*sinf(x*.68f);
 F y=curve*(.48f+.25f*flare)+.11f;
 F z=shift-.85f;
 F topY=y+.71f+.13f*lift+.41f*flare;
 F fall=1-.35f*open;
 V fulcrum{x,y,z},stop{x,y-.763f,z+.51f},base{x,topY,z-.55f};
 // Three fine graphite splines run across the discrete movements.
 if(j>0){
 rod(lastA,fulcrum,.14f,19,0,.082f);
 rod(lastB,stop,.071f,20,0,.047f);
 rod(lastC,base,.047f,2);
 }
 lastA=fulcrum;lastB=stop;lastC=base;
 auto root=move(fulcrum);
 // Concert action. The long front has a porcelain touch plate with a dark
 // underside. A second, shorter blade moves in the opposite direction.
 F alpha=-.092f+.045f*cosf(x*.52f)+(.194f+.029f*lift)*m.travel;
 F len=2.18f+.47f*shift+.43f*cosf(x*.96f+t*.27f);
 auto key=root.turn(0,0,alpha);
 F illuminate=smooth(m.light*2.71f);
 key.box({0,0,.37f*len},{.189f,.141f,len*1.26f},18,0,0,.027f);
 key.box({0,.089f,.45f*len},{.105f,.042f,1.05f*len},21,m.light*.81f);
 key.box({0,.114f,.38f*len},{.026f,.012f,len*.86f},15,.36f+1.85f*m.light);
 for(int side:{-1,1}){
 F breath=side*(.056f+.055f*open+.055f*flare+.089f*m.travel);
 auto blade=root.move({side*.123f,0,0}).turn(0,0,alpha*.68f+breath);
 F depth=len*(.918f+side*.044f);
 blade.box({0,0,.47f*depth},{.091f,.219f,depth*1.06f},side>0?13:20,.13f*m.light,0,.019f);
 blade.box({0,.117f,.564f*depth},{.081f,.023f,.823f*depth},side>0?20:11,.17f*m.light);
 blade.box({0,0,depth+.007f},{.107f,.203f,.032f},21,.1f+m.light);
 blade.box({0,.128f,depth*(1-.44f*illuminate)},{.076f,.019f,depth*.878f*illuminate},6,.98f+2.52f*m.light);
 blade.box({0,0,depth+.027f},{.094f,.177f*illuminate,.013f},6,2.41f*m.light);
 }
 key.box({0,.008f,len-.018f},{.208f,.172f,.111f},19);
 key.box({0,.016f,len+.042f},{.178f,.119f,.025f},15,.071f+1.82f*m.light);
 key.box({0,.0f,len+.059f},{.159f,.11f*illuminate,.019f},6,2.56f*m.light);
 // Short parallel flexures under the key preserve a readable fulcrum.
 auto low=move(stop).turn(0,0,-alpha*.07f+.041f);
 F reach=len-.91f;
 low.box({0,0,.5f*reach},{.309f,.09f,reach},21,.51f*m.light);
 low.box({0,.03f,reach},{.333f,.121f,.174f},19);
 low.box({0,.04f,reach+.093f},{.237f,.043f,.031f},13,.36f*m.light);
 for(int l:{-1,1}){
 V a=key.at({l*.106f,-.061f,len*.51f});
 V b=low.at({l*.106f,0,.088f});
 rod(a,b,.037f,20,0,.064f);
 rod(key.at({l*.106f,-.07f,len*.76f}),low.at({l*.106f,.03f,reach}),.032f,20);
 }
 // The upper instrument: tall folded resonators with a tapered diagonal cut.
 F crest=cosf(x*.59f-.33f*s)+.51f*cosf(x*.93f+.16f*s);
 F height=(2.25f+crest*.68f+.51f*offset)*mask;
 F rake=-.19f-.19f*cosf(.44f*x+s*.19f)-1.05f*open-.25f*up.travel;
 auto fin=move(base).turn(0,0,rake);
 auto tail=key.at({0,.01f,-.247f*len});
 rod(fulcrum,base,.081f,19,0,.12f);
 rod(tail,base+Z*.097f,.044f,20);
 // The concertina blades rake toward the back. Orange light progresses
 // along the smaller return leaf while the resonator is still in motion.
 F reach2=height+.41f*up.travel;
 F forward=.34f+.186f*up.travel;
 for(int d=0;d<5;d++){
 F fr=d*.25f;
 F rise=reach2*(.62f+.38f*fr);
 F depth=-.11f-.60f*fr-.29f*offset*fr;
 auto blade=fin.move({0,0,depth}).turn(0,0,-.093f*fr-.06f*up.travel);
 F width=d==0?.321f:d==4?.282f:.119f;
 blade.box({0,rise*.5f,0},{width,rise,.061f},d==0?18:d==4?13:d==2?21:20,.13f*up.light,0,.012f);
 blade.box({0,rise,.012f},{width+.006f,.045f,.094f},d==0?13:20,.14f*up.light);
 if(d==0){
 blade.box({0,rise*.5f,.043f},{.21f,rise*.958f,.023f},j%4==2?21:19,.31f*up.light);
 blade.box({0,rise*.96f,.06f},{.187f,.051f,.025f},11,.16f+up.light);
 F fill=smooth(up.light*3);
 blade.box({0,rise*(1-fill*.47f),.067f},{.195f,.94f*rise*fill,.022f},23,2.42f*up.light);
 }
 if(d>0)fin.box({0,.09f,depth},{.215f,.1f,.232f+.14f*offset},12);
 }
 if(choir>.002f){
   F bow=2.18f+.71f*cosf(x*.56f+s*.53f)+.18f*sinf(x*1.36f+.72f*s);
   V saddle=fin.at({0,reach2,.039f});
   V horizon={x*1.07f,4.57f+.62f*cosf(x*.47f-.55f*s)+.16f*sinf(x-.92f*s),-3.38f+.41f*cosf(x*.71f+.27f*s)};
   V pin=mixV(saddle,horizon,choir);
   if(j){
     rod(lastH,pin,.075f*choir,20,.16f,.135f*choir);
     rod(lastH+Y*(.137f*choir),pin+Y*(.137f*choir),.031f*choir,15,.21f+up.light);
   }
   lastH=pin;
   box(pin,{.183f*choir,.17f*choir,.161f*choir},19);
   F pluck=sat(1.5f*response('M',pitch,.64f,0,.055f,.62f));
   F halo=response('M',pitch,2.08f,0,.108f,.63f);
   box(pin+Z*.09f,{.125f*choir,.077f*choir,.042f},23,pluck*1.94f);
   for(int lane=-1;lane<=1;lane++){
     V foot=saddle+X*(.082f*lane),end=pin+X*(.041f*lane);
     V prev=foot;
     for(int i=1;i<=24;i++){
       F a=i/24.f;
       F vib=sinf(a*PI)*(.21f*up.vib+.15f*pluck*sinf(6*a+42*t)+.058f*lane+.23f*halo);
       V next=mixV(foot,end,a)+Z*(choir*vib)+X*(.038f*up.vib*sinf(a*PI));
       rod(prev,next,choir*(lane?.013f:.027f)+.021f*pluck*choir,lane==0?16:20,.1f+halo*1.68f);
       if(!lane&&pluck>.016f)rod(prev+Z*.024f,next+Z*.024f,.067f*pluck*choir,23,3.84f*pluck);
       prev=next;
     }
   }
 }
 // Fixed-end silver strings stretch from each saddle to the back of the fan.
 auto cap=fin.move({0,0,-.71f-.29f*offset}).turn(0,0,-.093f-.06f*up.travel);
 for(int lane=-1;lane<=1;lane++){
 V a=fin.at({.077f*lane,.04f,.072f}),b=cap.at({.077f*lane,reach2,.082f});
 // Rest the strings in front of the assembly to keep each string visible in profile.
 b=fin.at({lane*.079f,reach2,.055f-.02f*lane});
 V prev=a;
 for(int d=1;d<=9;d++){
 F f=d/9.f;
 V p=mixV(a,b,f)+fin.z*(sinf(f*PI)*(.17f+.066f*m.vib));
 rod(prev,p,lane==0?.019f:.012f,lane==0?16:20,.14f+1.29f*m.light);
 prev=p;
 }
 }
 fin.box({0,reach2,.028f},{.27f,.041f,.189f},20);
 fin.box({0,reach2,.13f},{.237f,.043f,.027f},up.light>.06f?23:19,2.24f*up.light);
 // Close the resonator in depth with a slender bridge over the three strings.
 rod(fin.at({0,reach2,.04f}),cap.at({0,reach2,0}),.039f,20,0,.084f);
 }
 // The suspended bass bridge. Every note has a matched pair of weights
 // shuttling on opposing diagonals instead of a third bank of keys.
 V old{};
 for(int j=0;j<24;j++){
 F x=(j-11.5f)*.492f;
 auto m=sub[j+23];
 F y=-1.03f-.25f*flare+.19f*sinf(x*.53f+.29f*s);
 F z=.032f+.45f*cosf(.54f*x-.27f*s)+.22f*open;
 V pivot{x,y,z};
 if(j)rod(old,pivot,.105f,18,0,.177f);
 old=pivot;
 F length=(1.37f+.67f*cosf(x*.64f+.29f*s)+.47f*flare)*(.48f+.52f*unfurl)*(1-.45f*close);
 auto track=move(pivot).turn(0,0,-.29f-.37f*open+.13f*sinf(x*.84f+.38f*s));
 track.box({},{.415f,.186f,.42f},19);
 for(int l:{-1,1}){
 F span=length+.81f;
 auto hanger=track.move({l*.103f,0,l*.061f}).turn(0,0,.129f*l);
 hanger.box({0,-span*.486f,0},{.031f,span,.039f},20);
 F h=length*.63f+(l==1?.27f+.52f*m.travel:.51f-.44f*m.travel);
 hanger.box({0,-h,0},{.182f,.54f,.216f},l==1?21:20,.51f*m.light);
 hanger.box({0,-h+.26f,0},{.186f,.064f,.225f},13);
 hanger.box({0,-h-.19f,.116f},{.153f,.109f,.021f},15,2.7f*m.light);
 hanger.box({0,-h,.119f},{.117f,.51f*smooth(m.light*2.44f),.023f},6,m.light*2.2f);
 hanger.box({0,-span*.48f,-.079f},{.071f,span*.93f,.032f},19);
 hanger.box({0,-span,.0f},{.161f,.031f,.139f},20);
 }
 track.box({0,-length-.87f,0},{.411f,.039f,.328f},21,.18f+k1*.29f);
 }
 if(t>89.34f){
   F q=ramp(89.34f,90.52f);
   // Withdraw the three registers towards their common hinge. The tines
   // rise on the near side of the hinge, on the same 31 pitch centres.
   for(auto &b:dataI){
     F d=1-smooth((t-89.48f-.016f*fabs(b.p.x/.393f))/.77f);
     b.p.y=b.p.y*d-1.71f*q;
     b.p.z=b.p.z*d-.83f*q;
     b.d.x*=d;b.d.y*=d;b.d.z*=d;b.d.w*=d;
   }
   dataI.erase(remove_if(dataI.begin(),dataI.end(),[](auto&i){return i.d.x<.001f||i.d.y<.001f||i.d.z<.001f;}),dataI.end());
   F f=ramp(89.34f,89.95f);
   F y0=yaw,r0=this->roll,d0=dist,p0=pitch;
   V loc=target;
   forks();
   cam(mixF(y0,yaw,f),mixF(p0,pitch,f),mixF(d0,dist,f),mixF(r0,this->roll,f),mixV(loc,target,f),mixF(36.2f,fov,f));
 }
}
