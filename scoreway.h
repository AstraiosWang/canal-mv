// The length of each carriage is its sounding duration. The score advances
// at constant speed, with onset always crossing the section z=0.
void scoreway(){
 F s=t-98.31f, speed=6.81f;
 F rise=interval(100.21f,102.67f,103.39f,105.44f);
 F spiral=interval(103.28f,105.98f,107.49f,109.61f);
 F dive=interval(108.36f,110.16f,110.81f,112.75f);
 F high=interval(98.16f,99.49f,100.17f,102.46f);
 F clear=ramp(112.84f,116.47f);
 F sh=stroke('N',.08f),bass=stroke('B',.18f),hit=stroke('K',.104f);
 F running=interval(109.58f,110.41f,110.67f,111.32f);
 F rot=.16f*sinf(s*.81f)+.29f*spiral;
 k=hit*.28f;g=0;n=0;
 lamp={-5.7f+6.5f*rise,7,3};fog=.43f;exposure=.78f;bloom=.82f;doff=6.51f;wide=34;
 light=.002f+.155f*rise+.38f*dive;
 auto frame=[&](F x,F z){
   F f=x/5.94f;
   F u=rot+(.021f+.094f*spiral)*z;
   F r=.52f+.13f*sinf(.53f*s);
   F fall=.36f*cosf(.38f*z-.81f*s+.39f*x);
   F radius=1.54f*f*f+.52f*cosf(.76f*x-.25f*z+.84f*s);
   F bend=.42f*sinf(.42f*z-.61f*s);
   F gap=(.57f+3.1f*clear)*clear;
   auto base=move({(1-clear)*bend,-.66f+(1-clear)*fall,z}).turn(u*(1-clear));
   return base.move({x+gap*tanhf(x*1.68f),radius+clear*(.44f*abs(x)-.32f),0})
     .turn(.23f*f*(1-clear)+clear*1.13f*tanhf(-x),0,0);
 };
 F az=-.36f-.37f*high+1.49f*rise-.28f*spiral+.67f*dive-.42f*sinf(.61f*s)*ramp(110.86f,112.49f);
 F el=.34f+.35f*high+.87f*rise+.19f*spiral+.85f*dive;
 F targetX=3.57f*high+.53f*rise+1.03f*spiral+1.14f*dive-1.47f*running;
 F roll=.17f*sinf(s*.68f)-.22f*rise+.44f*spiral-.42f*dive;
 F range=12.04f-5.24f*high-2.25f*spiral+.18f*dive;
 F forward=ramp(112.64f,116.33f);
 V center=frame(targetX,0).at({0,.65f,0});
 cam(mixF(az,.012f,forward),mixF(el,.086f,forward),mixF(range,10.14f,forward),mixF(roll,0,forward),
     mixV(center,{0,0,-3.12f},forward),37.f+17.7f*forward);
 // Tracks are continuous strips with a porcelain edge, a recessed central
 // groove, and blue suspension underneath. Sparse cross saddles carry the bass.
 auto& tr=score.tr['L'];
 for(int j=-14;j<=14;j++){
   int note=65+j;
   F x=.411f*j;
   F w=response('L',note,.57f,0,.052f,.28f);
   F delay=(14+j)*.022f;
   F energy=subAt(delay);
   F gap=1-.92f*clear*expf(-x*x*1.5f);
   auto pos=frame(x,-24);
   for(int i=1;i<=124;i++){
     F z=-24+i*.3125f;
     auto cur=frame(x,z);
     F taper=(1-smooth((z-6.2f)/6.81f))*gap;
     if(taper<=.004f)continue;
     F focus=expf(-z*z*.54f);
     int steel=(j+14)%5==0?19:18;
     rod(pos.at({0,-.126f,0}),cur.at({0,-.126f,0}),.264f*taper,steel,.073f*focus, .176f*taper);
     for(int l:{-1,1}){
       V d={l*.123f,0,0};
       rod(pos.at(d),cur.at(d),.041f*taper,l==1?19:21,.045f+1.72f*focus*w,.043f*taper);
     }
     if(j%3==0)rod(pos.at({0,-.26f,0}),cur.at({0,-.26f,0}),.062f*taper,15,.16f+.72f*energy,.058f*taper);
     if(i%4==0)cur.box({0,-.34f,0},{.346f*taper,.16f,.182f},21,.19f*energy);
     pos=cur;
   }
   auto b=frame(x,0);
   b.box({0,.024f,0},{.292f*gap,.05f,.234f},19);
   b.box({0,.053f,.056f},{.26f*gap,.019f,.067f},16,.42f+sh+.83f*hit);
   // A struck pitch opens at the exact crossing, then decays in place.
   for(int l:{-1,1}){
      auto pad=b.move({l*.179f,.017f,0});
      F h=.046f+.94f*w+.091f*hit;
      pad.box({0,.5f*h,0},{.035f,h,.35f},20,.31f*w);
      pad.box({0,h,0},{.046f,.055f,.33f},note==76?23:6,w*2.48f);
   }
 }
 // Sounding objects are built from contiguous machined sections. Their
 // normals follow the bank of the local track, including the torsion.
 for(int j=max(48,idx['L']-32);j<min(int(tr.a.size()),idx['L']+39);j++){
   auto e=tr.a[j];F age=t-e.t;
   if(e.t<98.32f||age< -3.12f||age>2.27f)continue;
   F x=.411f*(e.p-65),z=age*speed;
   F len=max(.341f,e.d*speed*.964f);
   F release=smooth((age+3.11f)/1.05f)*(1-smooth((age-1.05f)/1.14f));
   F w=e.w*(.44f+.56f*release);
   F fire=smooth((age+.056f)/.105f)*(1-smooth((age-e.d)/.32f));
   F tall=(.55f+1.23f*w+.48f*fire)*release;
   int mat=e.p==76||e.p==69?23:15;
   int count=max(4,int(len/.146f));
   F spacing=len/count;
   for(int d=0;d<count;d++){
     F fac=(d+.5f)/count;
     auto b=frame(x,z-fac*len);
     F height=tall*(.74f+.26f*sinf(fac*PI))*(1-.31f*fac);
     b.box({0,.134f+height*.5f,0},{.284f,height,spacing*.96f},d==0||d==count-1?19:d%5?13:21,.08f*fire,0,.011f);
     for(int sign:{-1,1}){
      b.box({sign*.149f,.14f+height*.47f,0},{.017f,height*.75f,spacing*.93f},mat,.18f+1.58f*fire);
     }
     b.box({0,.163f+height,0},{.278f,.067f,spacing*.96f},mat,.22f+2.27f*fire);
     b.box({0,.209f+height,0},{.128f,.024f,spacing*.87f},16,.18f+1.42f*fire);
     // Above the cap, a second bank of individual vanes opens only during a note.
     for(int l:{-1,1}){
       F h=fire*release*(.34f+.93f*w)*sinf(fac*PI);
       b.box({l*.106f,height+.218f+.5f*h,0},{.042f,h,spacing*.78f},l>0?20:21,.21f*fire);
       b.box({l*.106f,height+.218f+h,0},{.042f,.038f*fire,spacing*.78f},mat,2.2f*fire);
     }
     if(d==0){
       b.box({0,.14f+height*.54f,spacing*.52f},{.211f,height*.79f,.023f},mat,.43f+1.34f*fire);
       b.box({0,.14f+height*.52f,spacing*.64f},{.082f,height*.61f,.019f},16,1.1f+fire);
     }
   }
 }
}
