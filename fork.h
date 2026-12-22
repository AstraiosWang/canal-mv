// One continuous shot from the last chord through the first solo break.
// The thirty-one original pitch centres remain fixed until the last fill.
void forks(){
 const F s=t-90.f;
 F approach=ramp(89.4f,90.67f),fly=ramp(90.47f,91.98f);
 F pause=interval(91.18f,92.8f,93.83f,95.47f);
 F down=interval(94.51f,95.59f,96.36f,97.61f);
 F retreat=ramp(94.32f,95.69f),unfold=ramp(96.87f,98.026f);
 F full=ramp(96.41f,97.81f);
 F snap=stroke('N',.064f),accent=stroke('X',.081f),low=stroke('K',.09f);
 F lookX=-1.4f*approach+5.08f*fly-4.14f*retreat-.72f*down+1.06f*full;
 F lookY=.32f*fly+.16f*pause-.31f*retreat-.17f*full;
 F room=17.34f-6.24f*approach-6.73f*pause+1.96f*retreat+1.1f*full;
 F yaw=-.013f-.63f*approach+1.04f*fly-.39f*pause-.63f*retreat+.46f*full;
 F pitch=.004f+.28f*approach-.14f*fly+.22f*pause+.14f*retreat-.07f*full;
 F bank=-.106f*approach+.211f*fly-.21f*down-.114f*full;
 F settle=ramp(97.43f,98.031f);
 F p=t-98.31f;
 cam(mixF(yaw,-.25f+.17f*p,settle),mixF(pitch,.21f+.11f*sinf(p),settle),
    mixF(room,14.1f-3.71f*ramp(98.27f,99.81f),settle),mixF(bank,.12f*sinf(.93f*p),settle),
    mixV({lookX,lookY,.04f-.22f*pause},{},settle),36.2f-.2f*approach);
 k*=.26f;g*=.16f;n=0;
 light=.002f+.023f*pause+.09f*down;
 lamp={-3.5f+5.11f*fly-6.58f*retreat,6.5f,3.5f};
 exposure=.743f;doff=5.42f+4.82f*pause;bloom=.747f;wide=21;
 for(int j=-15;j<=15;j++){
   int note=66+j,l=j>0?1:-1;
   F x=.393f*j;
   F enter=ramp(89.63f+.016f*abs(j),90.69f+.016f*abs(j));
   F grace=enter*(j==0?1-ramp(96.46f,97.1f):1.f);
   if(grace<.003f)continue;
   F onset=drive('L',note,.078f,.251f),level=response('L',note,.41f,0,.047f,.271f);
   F sustain=key('L',note,.38f,.34f);
   F res=0;
   for(int i=0;i<11;i++){
     auto e=hit('L',i);F dt=t-e.t;if(dt>1.3f)break;
     if(e.p==note)res+=e.w*expf(-6.34f*dt)*sinf(dt*72.f);
   }
   F ring=sat(max(level*2.4f,onset*.8f));
   F bass=stroke('B',.173f);
   F spread=3.144f+6.49f*ramp(97.47f,99.13f)+.54f*unfold+.56f*sinf(PI*unfold);
   auto frame=move({l*spread,0,0}).turn(l*unfold*PI*.5f);
   F bend=.51f*sinf(.76f*x+.85f*s)+.26f*cosf(.44f*x-s*.67f);
   F shape=3.57f+.61f*cosf(.73f*x-1.15f*s)+.28f*sinf(1.1f*x+.47f*s);
   F ht=grace*mixF(shape+.41f*level+.19f*low,3.64f+.46f*cosf(.72f*x+l*1.37f),unfold);
   F centre=mixF(-.15f+bend+.15f*bass,.03f,unfold)+down*.29f*x;
   F z=mixF(.57f*sinf(.7f*x-.65f*s)+.34f*onset,-.41f,unfold);
   F rake=(.62f*cosf(.58f*x+.63f*s)-.19f*onset)*(1-unfold);
   // Turn the pair of upright banks into combs. Every fourth slot opens
   // between forks. The prongs stop exactly on the incoming comb's pitch.
   F seat=0;
   F y0=(abs(j)-8)*.516f;
   F edge=2.18f+.17f*y0*l+.37f*cosf(y0*1.59f+s*1.66f+l*.53f)+.24f*sinf(y0*2.53f-s*.84f);
   F base=5.76f+.47f*sinf(y0*1.33f+l*.65f+s*.62f);
   ht=mixF(ht,base-edge,seat);
   centre=mixF(centre,spread-(edge+base)*.5f,seat);
   z=mixF(z,-.57f+.61f*cosf(y0*1.28f+s*1.05f+l*.63f),seat);
   auto blade=frame.move({mixF(x-l*3.144f,l*y0,seat),centre*grace,z*grace}).turn(0,0,rake);
   F h=ht*.5f;
   // Dark sapphire shoe, with the tongue rising in a separate air slot.
   auto shoe=blade.move({0,-h,0});
   shoe.box({0,.158f*grace,0},{.35f,.316f*grace,.514f*grace},19);
   shoe.box({0,.096f*grace,.264f*grace},{.311f,.105f*grace,.016f*grace},21,bass);
   shoe.box({0,.017f*grace,.29f*grace},{.28f,.028f*grace,.026f*grace},15,.28f+snap+accent*1.42f);
   F fill=sat(2.25f*level);
   F reach=mixF(.37f+.36f*onset+.21f*fill,1.f,seat)*ht;
   shoe.box({0,reach*.5f,0},{.106f,reach,.245f*grace},21,.41f*level);
   shoe.box({0,reach*.5f,.126f*grace},{.057f,reach,.014f*grace},19);
   shoe.box({0,reach*.5f,.14f*grace},{.042f,reach*fill,.015f*grace},16,1.15f*level);
   shoe.box({0,reach,0},{.132f,.147f*grace,.29f*grace},13,.07f);
   shoe.box({0,reach,.151f*grace},{.13f,.116f*grace,.02f*grace},19);
   int color=note==76?23:6;
   shoe.box({0,reach,.167f*grace},{.13f,.116f*grace*ring,.011f*grace},color,2.45f*level);
   for(int sign:{-1,1}){
    auto leg=shoe.move({sign*mixF(.135f,.129f,seat),0,0}).turn(0,0,sign*(.039f+.11f*onset+.058f*res)*(1-seat));
    F len=ht*(sign<0?.948f+.052f*seat:1.f);
    int skin=sign<0?19:13;
    leg.box({0,.5f*len,0},{.097f,len,.435f*grace},skin,.048f*level,0,.019f);
    leg.box({0,.486f*len,.225f*grace},{.056f,.869f*len,.016f*grace},sign<0?21:20);
    leg.box({0,len*(1-.469f*ring),0},{.108f,.937f*len*ring,.475f*grace},note==76?23:14,.84f*level);
    leg.box({0,len*(1-.437f*ring),.243f*grace},{.076f,.873f*len*ring,.017f*grace},color,2.52f*level);
    leg.box({0,len,.0f},{.107f,.125f*grace,.471f*grace},21,.21f*sustain);
    leg.box({0,len,.239f*grace},{.104f,.061f*grace,.018f*grace},16,.19f+2.72f*level);
    leg.box({0,len+.077f*grace,0},{.1f,.027f*grace,.434f*grace},13,.41f+level);
   }
 }
}
