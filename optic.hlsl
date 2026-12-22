cbuffer Frame : register(b0){
 row_major float4x4 view, light;
 float4 eye,sun,dim,beat,amb,aim,extra,scan,glass;
}
struct Vert{float3 p:POSITION;float3 n:NORMAL;float4 loc:MATRIX0;float4 x:MATRIX1;float4 y:MATRIX2;float4 z:MATRIX3;float4 d:MATRIX4;};
struct Out{float4 p:SV_Position;float3 n:NORMAL;float3 w:WORLD;float3 uv:TEXCOORD;nointerpolation float4 m:MAT;nointerpolation float4 d:DATA;};
float3 pos(Vert v){
 if(v.d.w< -4.5)return v.p*v.d.xyz;
 if(v.d.w< -3.5){
 float a=v.p.x*v.y.w;
 return float3((v.d.x+v.p.y*v.d.y)*float2(cos(a),sin(a)),v.p.z*v.d.z+v.p.y*v.z.w);
 }
 if(v.d.w<0){
 float3 u=v.p*v.d.xyz;
 if(v.d.w< -2.5)u.z=v.p.z*v.z.w;
 return u;
 }
 float3 u=sign(v.p)*v.d.xyz;
 if(v.d.w>0)u-=sign(u)*v.d.w*(2.-abs(v.p));
 return u;
}
float3 rot(Vert v,float3 u){return v.x.xyz*u.x+v.y.xyz*u.y+v.z.xyz*u.z;}
Out mainVS(Vert v){
 Out o;
 if(v.d.w< -6.5){
   o.w=v.p;o.p=mul(float4(v.p,1),view);o.n=v.n;o.uv=v.x.xyz;
   o.m=float4(11,.01,v.loc.xy);o.d=v.d;return o;
 }
 o.uv=pos(v);o.w=v.loc.xyz+rot(v,o.uv);o.p=mul(float4(o.w,1),view);
 float3 norm=v.n;
 if(v.d.w< -2.5)norm=normalize(float3(v.n.xy*v.z.w/v.d.x,1));
 if(v.d.w< -3.5){
 float a=v.p.x*v.y.w;
 float2 q=float2(cos(a),sin(a));
 norm=normalize(float3(q*(v.n.y-v.n.z*v.z.w/v.d.y)+float2(-q.y,q.x)*v.n.x,v.n.z));
 }
 if(v.d.w< -4.5)norm=v.n;
 o.n=rot(v,norm);o.m=float4(v.loc.w,v.x.w,v.y.w,v.z.w);o.d=v.d;return o;
}
float4 sunVS(Vert v):SV_Position{if(v.d.w< -6.5)return mul(float4(v.p,1),light);return mul(float4(v.loc.xyz+rot(v,pos(v)),1),light);}
struct Pixel{float4 p:SV_Position;float2 uv:TEXCOORD;};
Pixel postVS(uint id:SV_VertexID){
 Pixel o;o.uv=float2((id<<1)&2,id&2);o.p=float4(o.uv*float2(2,-2)+float2(-1,1),0,1);return o;
}
Texture2D<float> shadow:register(t0);
Texture2D<float4> scene:register(t1),lo:register(t2),shine:register(t3);
SamplerState filt:register(s0);
SamplerComparisonState pcf:register(s1);
float hash(float2 p){float3 q=frac(p.xyx*float3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);return frac((q.x+q.y)*q.z);}
float vis(float3 p,float3 n){
 float3 q=mul(float4(p+n*.009,1),light).xyz;
 float2 uv=q.xy*float2(.5,-.5)+.5;
 float sh=0;
 [unroll]for(int j=0;j<4;j++){
 float2 off=(float2(j%2,j/2)-.5)*1.62;
 sh+=shadow.SampleCmpLevelZero(pcf,uv+off/3072,q.z-.000105);
 }
 return lerp(sh*.25,1,smoothstep(.47,.5,max(abs(uv.x-.5),abs(uv.y-.5))));
}
static const float3 pal[24]={
 float3(.011,.018,.030),float3(.052,.094,.135),float3(.37,.52,.63),float3(.87,.93,.94),
 float3(.012,.11,.73),float3(.045,.55,.84),float3(.27,.89,1),float3(1,.077,.013),
 float3(.86,.045,.006),float3(.115,.23,.33),float3(.004,.007,.01),float3(.70,.80,.84),
 float3(.006,.012,.026),float3(.81,.89,.94),float3(.003,.059,.404),
 float3(.085,.36,.86),float3(.56,.79,1.),float3(1.,.25,.06),
 float3(.009,.018,.036),float3(.057,.11,.143),float3(.49,.56,.62),
 float3(.008,.053,.34),float3(.56,.69,.87),float3(1,.154,.036)};
float3 bg(float2 uv){
 float g=saturate(.56+.31*uv.y-.31*uv.x+.22*sin(uv.y*2.7+aim.y));
 float3 dark=lerp(float3(.001,.002,.005),float3(.013,.025,.044),g*g);
 float3 bright=lerp(float3(.21,.33,.49),float3(1.14,1.33,1.39),g);
 return lerp(dark,bright,amb.x);
}
float4 environment(Pixel i):SV_Target{return float4(bg(i.uv),125);}
float4 lit(Out o):SV_Target{
 float3 N=normalize(o.n),V=normalize(eye.xyz-o.w),L=sun.xyz,R=reflect(-V,N);
 int id=(int)o.m.x;
 float3 al=pal[id];
 if(id==0&&o.m.z<=-100.) al=lerp(al,pal[20],saturate(-100.-o.m.z));
 float3 d=o.d.xyz-abs(o.uv);
 float edge=max(min(d.x,d.y),min(d.z,max(d.x,d.y)));
 float ao=vis(o.w,N);
 float align=dot(N,L);
 float rim=pow(1.-saturate(dot(N,V)),4);
 float3 H=normalize(V+L);
 float spec=pow(saturate(dot(N,H)),65.)*1.2+pow(saturate(dot(N,H)),390.)*3;
 float wind=dot(R,normalize(float3(.1,1.,.53)));
 float cut=dot(R,normalize(float3(-.92,.1,-.25)));
 float gloss=smoothstep(.71,.93,wind)*.46+smoothstep(.97,1.,wind)*1.2+smoothstep(.77,.82,cut)*.31+smoothstep(.93,.99,cut)*.65;
 gloss+=.28*(1-smoothstep(.01,.056,abs(R.y-.03)))*saturate(.3-R.z);
 float3 key=float3(1,.977,.93)*ao*saturate(align)*1.38;
 float3 bounce=float3(.54,.72,1.03)*(.18+.14*N.y+.16*saturate(-align)+.13*saturate(N.z));
 float3 c=al*(bounce+key);
 float metal=(id==2||id==9||id==1||id==11)?1:.18;
 float3 reflected=(gloss*(.10+metal*.53+rim*.63)+spec*ao*.75)*float3(.77,.89,1);
 c+=reflected*(.32+al*.68)*(.24+.76*ao);
 c+=rim*float3(.064,.15,.24)*(.36+.64*ao);
 float h=dot(N,normalize(float3(.8,.21,-.45)));
 c+=float3(.05,.37,.86)*pow(saturate(h),8)*(.19+beat.x*.32);
 float fine=hash(floor(o.uv.xy*float2(58,830)+o.uv.z*371));
 c*=.965+.07*fine;
 if(o.m.z>0 && o.d.w> -2.5){
 float u=o.uv.y+o.uv.x*.24+o.uv.z*.63;
 float v=o.uv.x+o.uv.z;
 float s=o.m.z;
 float fw=max(.001,fwidth(u));
 float pattern=1-smoothstep(.025,.035+min(.35,fw*s),abs(frac(u*s)-.5));
 float rows=1-smoothstep(.30,.49,abs(frac(v*2.)-.5));
 c*=1-pattern*saturate(1-fw*s)*(.14+.50*rows);
 if(o.m.z<15)c+=.092*float3(.34,.64,.79)*(1-smoothstep(.002,.009,abs(edge-.033)));
 }
 if(id==6||id==7)c=al*(.53+o.m.y);
 else if(o.d.w> -2.5)c+=al*o.m.y;
 if(id>=12&&o.d.w!= -3){
 float3 white=float3(.81,.92,1.);
 float3 horizon=normalize(float3(-.42,.8,.3));
 float zone=dot(R,horizon);
 float silk=smoothstep(-.75,.4,zone)*(1-smoothstep(.32,.47,zone));
 float strip=exp(-100*(zone+.35)*(zone+.35))+.67*exp(-180*(zone-.59)*(zone-.59));
 float veil=.5+.5*cos(dot(R,float3(3.9,-1.2,2.1))+1.8);
 float3 coat=white*(.013+.19*silk+.64*strip+.18*gloss+spec*.42);
 float3 refl=coat*(.21+.79*ao)+white*(.54*rim+.048*veil);
 if(id==12)c=al*(1.+key)+.246*refl+white*.012*o.m.y;
 if(id==13)c=al*(bounce*.94+key*.77)+refl*.38+al*o.m.y;
 if(id==14)c=al*(.4+veil*.32+key*.85+o.m.y)+refl*.28;
 if(id>=15)c=al*(.22+o.m.y)+refl*.33;
 }
 if(id>=18){
 float3 silver=float3(.76,.87,1.);
 float y=dot(R,normalize(float3(-.34,.832,.41)));
 float band=smoothstep(-.085,-.055,y)*(1.-smoothstep(.13,.39,y));
 float rimL=smoothstep(.415,.48,y)*(1.-smoothstep(.503,.52,y));
 float edgeLight=exp(-130*pow(abs(dot(R,normalize(float3(.78,.6,-.15)))+.22),2));
 float env=band*.66+rimL*.86+.23*edgeLight+.22*gloss;
 float br=clamp(.38+.5*N.y+.35*N.z,0.,1.);
 float3 coat=(.04+.57*ao)*silver*(env+spec*.32+rim*.71);
 c=al*(.14+.84*key+.21*br)+coat*(id==18?.171:id==19?.64:id==20?.67:.47);
 c+=al*o.m.y;
 if(id==22){
 float gl=dot(R,normalize(float3(.16,.84,.45)));
 float seam=1-smoothstep(.006,.012,abs(o.uv.z)/o.d.z);
 float3 sky=silver*(.007+.083*smoothstep(.01,.76,gl)+.06*(1-smoothstep(-.6,-.1,gl))+.23*edgeLight+band*1.06+rimL*.68+spec*.81);
 float3 floorTint=lerp(float3(.002,.003,.009),float3(.01,.06,.43),saturate(-R.z*1.09));
 float2 grid=frac(o.w.xy*4+R.xy*7./max(.26,-R.z));
 float tile=smoothstep(.06,.125,min(grid.x,grid.y));
 c=(sky*.74+floorTint*.75*(.09+.77*tile)+silver*.34*rim)*(1-.96*seam)+float3(.03,.23,.64)*o.m.y*(.27+seam);
 }
 if(id==23)c=al*(.44+o.m.y)+.21*coat;
 }
 if(o.d.w== -3){
 float a=length(o.uv.xy)/o.d.x;
 float pulse=exp(-75*pow(abs(a-o.m.y),2))*o.m.z;
 float fine=.5+.5*cos(a*265);
 c=(.4+.44*fine)*c+pulse*float3(.036,.55,.88)*1.7;
 c+=float3(.06,.17,.33)*(.54+.46*fine)*pow(saturate(1-a),2);
 if(id==12){
 float ring=cos(39*a-o.m.y*12)*.5+.5;
 c+=float3(.009,.092,.36)*ring*ring*o.m.z*smoothstep(.32,.5,a)*smoothstep(a-.22,a+.23,o.m.y);
 }
 }
 if(o.d.w< -6.5){
    float3 porcelain=c+pal[11]*.01;
    float u=o.uv.x,v=o.uv.y,s=o.uv.z;
    float band=o.m.z;
    float arc=dot(R,normalize(float3(.26,.89,.36)));
    float keyline=dot(R,normalize(float3(.11,.42,-.7)));
    float kick=dot(R,normalize(float3(.73,.31,-.27)));
    float soft=exp(-7*(arc-.62)*(arc-.62));
    float silk=pow(saturate(dot(R,normalize(float3(-.39,.83,.42)))),3.8);
    float white=exp(-64*(keyline-.39)*(keyline-.39))+.67*exp(-172*(arc+.36)*(arc+.36));
    float cut=exp(-354*(kick-.42)*(kick-.42))+.58*exp(-376*(arc-.6)*(arc-.6));
    float side=o.m.w;
    float3 steel=float3(.012,.024,.047)+float3(.76,.86,.99)*(.128+.78*soft+1.26*silk+.56*white+.7*cut+.18*rim);
    float3 indigo=float3(.001,.005,.022)+float3(.009,.058,.48)*(.058+.59*soft+1.31*silk+.83*white)+float3(.26,.53,.92)*(.28*cut+.22*rim);
    float3 darkface=float3(.003,.009,.022)+float3(.09,.19,.34)*(.52*soft+.67*white+.55*silk+.73*cut);
    float3 body=lerp(steel,indigo,side);
    float pool=smoothstep(1.91,3.81,eye.w)*(1.-smoothstep(4.03,5.43,eye.w));
    float brush=.5+.5*cos(v*5.1+u*2.6-1.4*eye.w);
    body=lerp(body,indigo,pool*(.14+.58*brush));
    body+=float3(.025,.088,.25)*pool;
    if(side>1.5)body=lerp(darkface,steel,.13+.65*rim);
    if(side>1.5&&v>.005&&v<.995)body*=.21+.79*smoothstep(1.1,2.02,eye.w);
    float beam=exp(-41*(arc-.48)*(arc-.48));
    body+=float3(.39,.49,.61)*beam*(1.-.62*smoothstep(1.3,2.,eye.w));
    float edge=smoothstep(.93,.97,abs(s))*smoothstep(1.12,1.81,eye.w);
    float aa=max(fwidth(v),.0001);
    float etch=1-smoothstep(.003,.003+aa,abs(v-.912));
    float strip=1-smoothstep(.009,.009+aa,abs(v-.057));
    float groove=1-smoothstep(.011,.011+aa,abs(v-.912));
    float striation=hash(float2(floor(v*1360),floor(u*5)));
    body*=.995+.01*striation;
    body=lerp(body,steel*1.41,edge*.68);
    body=lerp(body,darkface,groove);
    body=lerp(body,indigo,strip*.82);
    c=body*(.16+.84*ao)+float3(.26,.56,.98)*(.25*etch+.018*edge);
    c+=o.d.z*(float3(.029,.25,.95)*(.18+edge*.55)+float3(.67,.81,1.0)*strip*2);
    c=lerp(c,porcelain,o.m.z);
 }
 float z=1/o.p.w;
 float f=max(0,z-aim.x*.86);
 c=lerp(c,bg(o.p.xy*float2(1./extra.w,1.777777/extra.w)),1-exp(-.006*f*f*amb.z));
 if(glass.w<-.5 && id!=22){
   float2 r=abs(o.w.xy);
   r=max(0.,r-2.10*glass.y*r/max(.22,max(r.x,r.y)));
   float reach=length(r/float2(9.23,6.54));
   float clarity=1-smoothstep(.51,.986,reach);
   float3 air=bg(o.p.xy*float2(1./extra.w,1.777777/extra.w));
   c=lerp(air,c,clarity);
   z=lerp(125.,z,smoothstep(.015,.33,clarity));
 }
 return float4(c,z);
}
float4 small(Pixel i):SV_Target{
 float4 s=0;
 [unroll]for(int j=0;j<4;j++)s+=scene.SampleLevel(filt,i.uv+(float2(j%2,j/2)-.5)*dim.xy*1.55,0);
 return s*.25;
}
float4 bloom(Pixel i):SV_Target{
 float3 glare=0;
 float2 a=float2(1,0);
 [unroll]for(int j=1;j<=18;j++){
 a=float2(a.x*(-.73737)-a.y*.67549,a.y*(-.73737)+a.x*.67549);
 float3 v=lo.SampleLevel(filt,i.uv+dim.xy*a*(1+j*.65+j*j*.067),0).rgb;
 glare+=max(v-1.1,0)*.056;
 }
 [unroll]for(int k=-7;k<=7;k++){
 float3 v=lo.SampleLevel(filt,i.uv+float2(k*abs(k)*2.1,0)*dim.xy,0).rgb;
 glare+=max(v-1.53,0)*.011;
 }
 return float4(glare,1);
}
float3 curve(float3 c){
 c=max(0,c);return saturate((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14));
}
float circleLine(float d,float a,float width,float aa){return 1-smoothstep(width-aa,width+aa,abs(d-a));}
float4 post(Pixel i):SV_Target{
 float2 uv=i.uv;float2 r=(uv-.5)*float2(1.77,1);
 float lens=glass.x, mask=0, edge=0,inside=0,metal=0,spark=0;
 float2 eyeUV=r;float rad=0,theta=0;
 if(lens>.00001){
  float side=uv.x>.5?1:-1;
  float split=smoothstep(.035,.98,glass.y);
  float radius=glass.z*(.37+.63*lens)*(1-.14*split);
  float2 z=(r-float2(side*.302*split,.012))/radius;
  rad=length(z);theta=atan2(z.y,z.x);
  float2 rotated=z;
  float angle=side*split*(.122+.04*sin(eye.w*1.8));
  rotated=float2(cos(angle)*z.x+sin(angle)*z.y,-sin(angle)*z.x+cos(angle)*z.y);
  float aa=.84/(dim.w*radius);
  float taper=smoothstep(.0,.064,abs(uv.x-.5));
  float smoothSplit=lerp(1,taper,split*(1-smoothstep(.75,.95,split)));
  mask=lens*(1-smoothstep(.985,1.,rad))*smoothSplit;
  float2 lensUV=float2(.5,.5)+float2(.5625,1.)*radius*rotated*(.61+.375*pow(saturate(rad),4));
  lensUV.x+=.027*split*side;
  uv=lerp(uv,lensUV,mask);
  float glint=.5+.5*cos(theta*2-.84+eye.w*1.12);
  edge=lens*max(circleLine(rad,1,.006,aa),.74*circleLine(rad,.932,.0024,aa));
  metal=lens*circleLine(rad,1.024,.018,aa);
  float index=frac(atan2(z.y,z.x)*22.28169+eye.w*.792);
  metal=max(metal,lens*circleLine(rad,1.067,.016,aa)*(1-smoothstep(.08,.185,abs(index-.5))));
  inside=glint;
  spark=lens*circleLine(rad,.969,.009,aa)*smoothstep(.885,.99,cos(theta-eye.w*2.6+side*split))*(.72+glass.w);
 }
 float slice=step(.74,hash(float2(floor(uv.y*17),floor(eye.w*22))));
 float sn=beat.y;
 uv.x+=slice*sn*sn*.003*sign(r.y+.034);
 if(extra.x>0.5){
 float ix=floor(uv.x*extra.x);float v=(ix+.5)/extra.x;
 uv.x+=((ix%2)-.5)*extra.y;
 uv.y+=(v-.5)*extra.z;
 }
 uv=1-abs(1-abs(uv));
 float4 s=scene.SampleLevel(filt,uv,0);
 float z=s.a;
 float2 a=float2(.85,.52);float occ=0;
 float focus=saturate(abs(z-aim.x)/max(1.,z)-.19);
 float dof=min(3.5,focus*amb.w);
 float radius=clamp(.028*dim.w/max(.5,z),2,23);
 float wt=2;
 float3 c=s.rgb*2;
 [unroll]for(int k=0;k<10;k++){
 a=float2(a.x*(-.73737)-a.y*.67549,a.y*(-.73737)+a.x*.67549);
 float2 offset=a*(.14+.089*k);
 float z1=scene.SampleLevel(filt,uv+offset*dim.xy*radius,0).a;
 float dz=z-z1;
 occ+=saturate((dz-.014)*14)*saturate(1-abs(dz)*1.36);
 float4 n=scene.SampleLevel(filt,uv+offset*dim.xy*(.54+dof),0);
 float f=z>37.?0:(abs(z-n.a)>2.?.08:.76);
 c+=n.rgb*f;wt+=f;
 }
 c/=wt;
 c*=1-min(.73,occ*.112);
 float2 diff=(.29+sn*.72)*dim.xy*r;
 float4 red=scene.SampleLevel(filt,uv+diff,0),blue=scene.SampleLevel(filt,uv-diff,0);
 c.rb=lerp(c.rb,float2(red.r,blue.b),.13);
 c+=shine.SampleLevel(filt,uv,0).rgb*float3(.40,.46,.5)*amb.y;
 c*=aim.z*(1-.29*dot(r,r));
 if(lens>0){
   float fade=pow(saturate(rad),3.);
   c=lerp(c,c*float3(.61,.83,.91)+fade*float3(.023,.085,.16)*inside,mask);
   c=lerp(c,lerp(float3(.008,.019,.044),float3(.24,.38,.49),pow(inside,4)),metal);
   c=lerp(c,float3(.19,.57,.89)*(.78+1.4*inside),edge);
   c=lerp(c,float3(1.2,.095,.006),saturate(spark));
 }
 c=pow(curve(c),.45455);
 float settle=smoothstep(7.57,8.23,eye.w);
 c+=lerp((hash(i.p.xy)-.5)*.007,(hash(i.p.xy+floor(eye.w*60)*.017)-.5)*.024,settle);
 return float4(c*aim.w,1);
}
Texture2D<float4> outA:register(t4),outB:register(t5),outC:register(t6);
float4 joinPS(Pixel i):SV_Target{
 float2 uv=i.uv;
 float t=scan.x;
 float2 c=uv-.5;
 if(scan.y==10||scan.y==11){
   float k=t*t*(3.-2.*t);
   float split=scan.y==10?1.14-.64*k:.5-.64*k;
   float f=uv.x+.166*c.y-split;
   float a=smoothstep(-dim.x,dim.x,f);
   float3 left=outA.SampleLevel(filt,uv,0).rgb;
   float3 right=outB.SampleLevel(filt,uv,0).rgb;
   return float4(lerp(float3(.018,.032,.05),lerp(left,right,a),smoothstep(dim.x,2.8*dim.x,abs(f))),1);
 }
 if(scan.y==7){
   float hi=scan.x,lo=scan.z;
   float v=uv.y+scan.w*c.x*saturate(9*max(hi,lo))*saturate(9*(1-lo));
   float a=hi>.00001?smoothstep(-dim.y,dim.y,hi-uv.y-scan.w*c.x*saturate(hi*11)):0;
   float b=lo>.00001?smoothstep(-dim.y,dim.y,lo+uv.y+scan.w*c.x*saturate(lo*11)*saturate((1-lo)*11)-1):0;
   float3 mid=outA.SampleLevel(filt,uv+float2(0,.5*(lo-hi)),0).rgb;
   float3 up=outB.SampleLevel(filt,uv+float2(0,.5*(1-hi)),0).rgb;
   float3 down=outC.SampleLevel(filt,uv-float2(0,.5*(1-lo)),0).rgb;
   float rim=min(hi>.00001?abs(hi-uv.y-scan.w*c.x*saturate(hi*11)):1,lo>.00001?abs(lo+uv.y+scan.w*c.x*saturate(lo*11)*saturate((1-lo)*11)-1):1);
   float gap=smoothstep(dim.y,3.4*dim.y,rim);
   return float4(lerp(float3(.019,.034,.055),lerp(lerp(mid,up,a),down,b),gap),1);
 }
 float2 aspect=float2(1.777778,1.);
 float rate=t*t*(3.-2.*t);
 float aperture=sin(3.14159265*t);
 float radius=length(c*aspect);
 float along=dot(c,float2(1.,.14));
 float field=scan.y==1?along:scan.y==2?-along:scan.y==3?radius-.47:scan.y==4?.47-radius:0.;
 if(scan.y==5||scan.y==6)field=radius-.47;
 if(scan.y==9)field=uv.y-.5;
 if(scan.y==8)field=2*abs(c.x)-.5;
 if(scan.y==12)field=2*abs(c.y+.052*sin(c.x*8+eye.w*1.64))-.5;
 if(scan.y==13)field=c.y+.065*sin(c.x*11+eye.w*1.69);
 if(scan.y==14)field=max(abs(dot(c*aspect,float2(.984,.178))),abs(dot(c*aspect,float2(-.178,.984))))-.482;
 float w=scan.y>=12?.21:scan.y==9?.174:scan.y==8?.32:scan.y==0?.68:scan.y==3||scan.y==4?.48:.405;
 // Focus travels a little ahead of the subject. Ensure zero drift on the first
 // and last frames, including the four corners of the image.
 float f=lerp(t,rate,.33);
 float amount=smoothstep(-w,w,(f-.5)*(1.21+2*w)-field);
 if(scan.y==0)amount=smoothstep(0,1,t);
 float push=scan.y==14?.218:scan.y==9?0:scan.y==8?.143:scan.y==6?.078:scan.y==0?.0:.039;
 float2 first=uv-c*push*rate;
 float2 second=uv+c*push*(1.-rate)*(.65-abs(c.x));
 float2 dir=(scan.y==1||scan.y==2?float2(scan.y==1?1.:-1.,.08):c*aspect*1.57);
 float2 blurStep=dir*dim.xy*(dim.z/1920.)*(scan.y==8?2.8:1.82)*aperture*aperture;
 if(scan.y==0||scan.y==9)blurStep=0;
 float3 A=0,B=0;
 [unroll]for(int j=-3;j<=3;j++){
    float weight=(4-abs(j))*.0625;
    A+=weight*outA.SampleLevel(filt,first+blurStep*j*amount,0).rgb;
    B+=weight*outB.SampleLevel(filt,second+blurStep*j*(1.-amount),0).rgb;
 }
 return float4(lerp(A,B,amount),1);
}
