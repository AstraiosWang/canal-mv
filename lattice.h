// Harmonic lattice. Horizontal neighbours are a fifth apart.
// On the other two axes the intervals are a major and a minor third.
// No octave folding: each sounding pitch has one piston, nearest the origin.
void lattice(const vector<LineNote>&part,F gate){
 static const auto positions=[]{
    array<V,29> cells{};
    for(int i=0;i<29;i++){
      int best=999;
      for(int j=-6;j<=6;j++)for(int h=-6;h<=6;h++){
        int cost=j*j+j*h+h*h;
        if(66+7*j+4*h==i+50&&cost<best){
          best=cost;cells[i]={j+.5f*h,0,.8660254f*h};
        }
      }
    }
    return cells;
 }();
 F s=t-186,approach=ramp(184.97f,188.12f),pull=ramp(187.92f,191.64f);
 F reverse=ramp(191.31f,194.69f),scan=ramp(194.5f,197.75f),home=ramp(197.24f,200.45f);
 F breathe=interval(190.26f,192.37f,193.13f,195.36f);
 F tilt=.38f+.31f*approach+.872f*pull-1.222f*reverse+.44f*scan-.21f*home+.12f*interval(193.36f,194.48f,195.92f,197.43f);
 F az=.74f-.155f*s-.19f*approach-.8f*reverse+.32f*scan+1.98f*home;
 F depth=13.94f-6.81f*approach+17.29f*pull-18.04f*reverse+2.89f*scan+5.19f*home;
 V aim={.07f+.26f*approach-.33f*pull+.86f*reverse-.48f*scan-.38f*home,
   -.05f+.43f*approach-.38f*pull+.56f*reverse-.43f*scan,
   -1.08f*approach+1.08f*pull-.69f*reverse+1.07f*scan-.38f*home};
 F turn=.16f-.34f*approach+.3f*pull-.235f*reverse+.27f*scan-.17f*home;
 cam(mixF(yaw,az,gate),mixF(pitch,tilt,gate),mixF(dist,depth,gate),mixF(roll,turn,gate),
   mixV(target,aim,gate),37.2f);
 light=mixF(light,.003f+.022f*breathe,gate);
 lamp=mixV(lamp,{-4.7f+2.6f*scan,6.46f,-2.1f+4.3f*pull},gate);
 doff=mixF(doff,4.1f+2.2f*approach-3.1f*pull+2.09f*reverse,gate);
 bloom=mixF(bloom,.93f,gate);exposure=mixF(exposure,.78f,gate);
 struct Strike{V origin;F age,w,d,way;bool melody;};
 vector<Strike> notes;
 for(auto&e:part){
    F dt=t-e.start;
    if(dt<-.052f||dt>1.94f||e.p<50||e.p>78)continue;
    bool m=e.kind=='M';F way=(m!=(e.start>192.46f))?-1.f:1.f;
    notes.push_back({positions[e.p-50],dt,e.w,e.d,way,m});
 }
 auto hex=[&](V p,F r,F h,int material,F glow=0){
    if(h<.001f||r<.001f)return;
    dataI.push_back({pack(p,material),pack(X,glow),pack(Y,0),pack(Z,0),{r,h*.5f,r,-6}});
 };
 F bass=subAt(0);
 F accent=stroke('K',.083f);
 for(int j=-8;j<=8;j++)for(int h=-8;h<=8;h++){
    int edge=max({abs(j),abs(h),abs(j+h)});
    if(edge>7)continue;
    V here={j+h*.5f,0,.8660254f*h};
    F x=here.x,z=here.z,r=mag(here);
    F enter=smooth((gate-.034f-.093f*r-.008f*z)/.31f);
    if(enter<.002f)continue;
    int midi=66+7*j+4*h;
    bool active=midi>=50&&midi<=78&&mag(here-positions[midi-50])<.1f;
    F blue=0,amber=0,cyan=0,orange=0,hold=0;
    for(auto &a:notes){
       V d=here-a.origin;F range=mag(d);
       if(range<.01f){
          F value=a.w*smooth((a.age+.031f)/.097f)*(1-smooth((a.age-.57f*a.d)/.38f));
          hold=max(hold,value*min(1.f,a.d*3.1f));
          auto &v=a.melody?amber:blue;v=max(v,value);
       }else{
          F wait=a.age-range*.088f;
          if(wait<0||wait>.69f)continue;
          F dir=.14f+.86f*smooth(.5f+.67f*d.x*a.way/range);
          F wave=a.w*dir*smooth(wait/.115f)*(1-smooth((wait-.096f)/.316f))*expf(-range*.125f);
          auto &v=a.melody?orange:cyan;v=max(v,wave);
       }
    }
    F strike=max(blue,amber),swell=max(orange,cyan);
    F pluck=smooth(strike*1.53f);
    F wave=smooth(swell*1.54f);
    F outer=smooth((r-2.12f)/4.69f);
    F low=subAt((7-r)*.064f);
    F slope=.175f*cosf(.94f*x-.76f*s)+.134f*sinf(.91f*z+.92f*s);
    F peak=.5f+.5f*cosf(3*atan2f(z,x)-s*.97f);
    F bassRise=outer*(.04f+(.95f+.82f*breathe)*peak+1.41f*low+.29f*accent);
    F altitude=slope+bassRise+.94f*wave+.28f*pluck+.21f*hold;
    F width=1.04f+.097f*breathe+.043f*scan;
    V base={x*width,-.63f+altitude-.27f*(1-enter)-1.38f*(1-gate),z*width};
    F tall=(.79f+altitude)*enter;
    int dye=amber>blue?23:15,shine=orange>cyan?23:15;
    F R=.542f*enter;
    // Sleeves are inset so even their most extended neighbours cannot intersect.
    hex(base-Y*(.5f*tall),R,tall,18);
    hex(base-Y*(.118f*enter),R*1.006f,.038f*enter,21,low);
    hex(base,R,.109f*enter,active?20:18);
    hex(base+Y*(.067f*enter),.93f*R,.047f*enter,18);
    F extension=(.086f+.74f*pluck+.36f*hold)*enter;
    V top=base+Y*(.095f*enter+extension);
    hex(top-Y*(.5f*extension),.746f*R,extension,21,.17f+strike);
    hex(top,.916f*R,.12f*enter,active?20:edge==7?21:19,.12f*wave);
    hex(top+Y*(.073f*enter),.812f*R,.035f*enter,active?19:18);
    hex(top+Y*(.103f*enter),.754f*R,.052f*enter,active?19:18,.023f+.41f*wave);
    if(active){
       hex(top+Y*(.137f*enter),R*.588f,.024f*enter,20,.03f);
       hex(top+Y*(.16f*enter),R*.521f,.032f*enter,18);
       hex(top+Y*(.181f*enter),R*.472f,.022f*enter,21,.38f);
       hex(top+Y*(.194f*enter),R*(.128f+.352f*pluck),.015f*enter,dye,4.1f*strike);
    }else{
       hex(top+Y*(.135f*enter),R*.522f,.026f*enter,19);
       hex(top+Y*(.156f*enter),R*.446f,.03f*enter,18);
       auto q=move(top).turn(0,PI*(h+j)/3);
       for(int i=-1;i<=1;i++)q.box({0,.178f*enter,.069f*i*enter},{(.21f-.056f*abs(i))*enter,.019f*enter,.023f*enter},i==0?15:19,.08f+.49f*wave);
    }
    // Six mitred brightwork ribs; successive perimeters carry a delayed response.
    for(int l=0;l<6;l++){
       auto arm=move(top).turn(0,l*PI/3);
       F len=R*.824f;
       F edgeL=active?.104f:.053f;
       arm.box({.724f*R,.113f*enter,0},{.045f*enter,edgeL*enter,len},active?13:19);
       arm.box({.724f*R,(.119f+.5f*edgeL)*enter,0},{.039f*enter,.014f*enter,len*(.047f+.803f*wave*wave)},shine,.072f+1.86f*swell);
       arm.box({.852f*R,-extension-.29f*tall,0},{.026f*enter,.41f*tall,.063f*enter},21,low);
       if(!active)arm.box({.584f*R,.141f*enter,0},{.024f*enter,.019f*enter,len*.81f},21,.06f+wave);
       if(active){
          arm.box({.62f*R,-.49f*extension,0},{.038f*enter,extension,.19f*enter},19);
          arm.box({.654f*R,-.48f*extension,0},{.012f*enter,extension*.83f,.048f*enter},dye,2.41f*strike);
       }
    }
    if(strike>.002f){
      for(int level=0;level<3;level++)
       hex(top-Y*((.13f+level*.103f)*pluck*enter),.79f*R,.021f*pluck*enter,dye,1.6f*strike);
    }
 }
}
