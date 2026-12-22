// The percussive field is built from independent metal lamellae.
// A hit travels through the array at finite speed and survives the next strike.
void percussion(){
 int seq=t<40?0:t<80?1:t<140?2:t<155?3:4;
 F when[]={29.079f,58.488f,132.462f,145.386f,176.546f};
 F start=when[seq],s=t-start;
 F f=ramp(start-.79f,start+(seq==3?3.88f:2.11f));
 F high=stroke('N',.069f),low=stroke('K',.067f);
 F release=seq==3?ramp(147.99f,149.78f):0;
 F snare=seq==4?ramp(176.83f,178.66f):0;
 F unfold=seq==1?ramp(58.78f,60.99f):0;
 light=seq==2?.69f:seq==1?.81f*(1-ramp(57.87f,59.63f))+.002f:.002f;
 lamp={-4.61f+f*3.16f,-2.5f,6.7f};
 exposure=.795f;bloom=.96f;doff=8.1f;wide=23;fog=.64f;
 if(seq==0){
 F push=interval(28.28f,29.16f,29.62f,30.98f);
 cam(-.57f+.66f*f,-.731f+.65f*ramp(29.28f,31.04f),14.64f-6.94f*push,.21f-.26f*f,{-.91f+1.71f*f,.079f,.38f});}
 if(seq==1)cam(.13f-.96f*f,-.52f-.51f*f,10.21f+1.92f*f,-.18f+.32f*f,{-.48f-2.34f*f,.17f,.01f});
 if(seq==2)cam(.73f-.92f*f,-.34f-.62f*f,8.9f+3.1f*f,-.38f+.66f*f,{1.06f-1.68f*f,.16f,.11f});
 if(seq==3)cam(-.93f+1.04f*f,-1.21f+1.18f*ramp(145.2f,149.15f),11.72f-2.83f*ramp(145.24f,147.21f)-2.5f*release,.16f+.32f*f,{1.63f*(f-.71f),0,.06f});
 if(seq==4)cam(.53f-.72f*f,-.98f+.78f*f,8.41f+5.38f*f,-.18f+.33f*f,{1.3f-2.52f*f,0,.08f});
 k*=.20f;n*=.22f;g*=.24f;
 auto pos=[&](Event e){
 F dt=e.t-start;
 if(seq==3)return V{2.43f*sinf(dt*5.17f-.69f),1.24f*cosf(dt*6.21f),0};
 if(seq==4)return V{2.19f*cosf(dt*4.63f),.63f*sinf(dt*6.73f),0};
 if(seq==1)return V{-.17f,.03f,0};
 F side=seq==2?-1.f:1.f;
 return V{side*(dt<.11f?-1.33f:1.36f),dt<.11f?.33f:-.16f,0};
 };
 auto &tr=score.tr['K'].a;
 int first=score.tr['K'].at(start-.193f)+1;
 int last=score.tr['K'].at(start+(seq==3?2.93f:seq==4?1.68f:.72f));
 int i0=clamp(idx['K'],first,last),i1=min(last,i0+1);
 auto a=tr[i0],b=tr[i1];
 F duration=b.t-a.t;
 F u=sat((t-a.t)/max(.04f,duration));
 V ball=mixV(pos(a),pos(b),smooth(u));
 F loft=(duration<.17f?.228f:min(1.96f,4.23f*duration))*4*u*(1-u);
 if(t<tr[first].t)loft=1.76f*smooth((tr[first].t-t)/.38f);
 if(t>tr[last].t)loft=1.39f*smooth((t-tr[last].t)/.41f);
 F vanish=ramp(tr[last].t+.139f,tr[last].t+.884f);
 ball.x+=vanish*(seq==1?-3.68f:1.13f);
 ball.y+=vanish*1.13f;
 F size=.634f*(1-vanish);
 // Slightly separated coils of bright reflected edge light at each wavefront.
 auto field=[&](F x,F y,F&em,F&rim){
 F z=0;
 for(int j=min(last,idx['K']);j>=first;j--){
 auto e=tr[j];F lag=t-e.t;if(lag>1.18f)break;
 V p=pos(e);
 F dx=x-p.x,dy=y-p.y;
 F r=sqrtf(dx*dx+dy*dy);
 F speed=seq==3?11.43f:9.78f;
 F tau=lag-r/speed;
 F strength=e.w/(1+.33f*r);
 F q=tau/.087f;
 F v=expf(-q*q*1.1f)*smooth(lag/.052f);
 F crest=strength*v;
 F wake=strength*smooth((tau-.019f)/.108f)*expf(-max(tau,0.f)*6.54f)*sinf(tau*39);
 z+=(1.13f*crest+1.09f*wake)*smooth(r/1.25f);
 em+=crest+.19f*abs(wake);
 rim+=strength*expf(-q*q*12)*smooth(lag/.033f);
 }
 auto e=hit('N');
 F dt=t-e.t-(x+5.6f)*.029f;
 F sweep=e.w*expf(-dt*dt*69)*smooth((t-e.t)/.028f);
 z+=sweep*(.48f+.23f*cosf(14*y+dt*34));
 em+=sweep*.58f;
 F gap=max(abs(x),abs(y));
 z+=unfold*(1.38f*cosf(x*.65f+y*.36f)+.87f*sinf(.82f*x))*smooth(abs(y)/3);
 z+=.26f*snare*sinf(x*.62f+1.71f*y)+.027f*cosf(x*.62f+.54f*y+t*2.63f);
 z-=release*4.51f*(1-smooth(gap/3.81f));
 F dx=x-ball.x,dy=y-ball.y;
 F proximity=1-smooth((sqrtf(dx*dx+dy*dy)-.64f)/.57f);
 return mixF(z,min(z,.52f*loft),proximity*(1-vanish));
 };
 if(size>.005f){
 ball.z=size+loft+.048f;
 move(ball).turn(s*.67f,.21f,.18f+.26f*s).orb(size,low);
 }
 // Extend the playing field past the frame, then blend both colour
 // and depth into the studio background in world space.
 pa.glass={0,release*release,0,-1};
 const int nx=85,ny=61;
 for(int j=0;j<ny;j++){
 F y=(j-30)*.221f;
 for(int i=0;i<nx;i++){
 F x=(i-42)*.222f;
 if(x*x/86.49f+y*y/43.56f>1.03f)continue;
 F em=0,rim=0;
 F z=field(x,y,em,rim);
 if(seq==1){
 F row=ramp(58.83f+.038f*(42-j),59.75f+.023f*(42-j));
 F comb=(i%3==1?.88f:i%3==0?.041f:.13f)*row;
 z+=comb*(.71f+.29f*cosf(y*.68f+x*.24f));
 em+=comb*.87f;
 rim+=.34f*comb*powf(.5f+.5f*cosf(1.34f*y+7.42f*s),4);
 }

 F depth=1.22f+.61f*subAt(.036f*(x+7.24f));
 F open=release*release;
 F gap=max(abs(x),abs(y));
 F apart=open*(2.1f+1.85f*(1-smooth(gap/5.4f)));
 F dx=x+apart*x/(.19f+gap),dy=y+apart*y/(.19f+gap);
 if(release>.59f&&gap<.02f)continue;


 auto q=move({dx,dy,z});
 F width=.213f;
 F thick=.052f+.061f*sat(em);
 int metal=seq==2?13:18;
 if(seq==1&&s>0)metal=18;
 q.box({0,0,-depth*.5f-.081f},{.179f,.173f,depth},21,.08f+.32f*em,0,.008f);
 q.box({0,0,-.063f},{.196f,.187f,.056f},21,.098f+.29f*em);
 q.box({0,0,-thick*.5f},{width,.211f,thick},metal,.42f*em,0,.01f);
 if(i%8==0&&j%4==0)q.box({0,-.08f,.003f},{.157f,.015f,.007f},19,.08f+.37f*em);
 if(em>.005f||rim>.003f){
 F glow=smooth(em*2);
 q.box({0,-.082f,.009f},{.185f*glow,.026f,.007f},16,.66f+rim*4.6f);
 q.box({0,0,.003f},{.195f,.156f*sat(rim*2.3f),.006f},15,em*1.24f);
 }
 if(j%7==0&&i%3==0&&high>.006f){
 F ht=high*expf(-.066f*x*x)*(.44f+.34f*rnd(i*13+j));
 q.box({0,0,.017f+ht*.5f},{.039f,.015f,ht},j%14?16:23,ht*2);
 }
 }}
 // Short linear ribbons follow the snare across the field.
 for(int l=0;l<5;l++){
 auto e=hit('N',l);F age=t-e.t;if(age>.75f)break;
 F v=e.w*sinf(PI*age/.75f);
 for(int j=0;j<13;j++){
 F x=-7.68f+age*24.46f-(j%5)*.082f,y=(j-6.f)*.271f;
 F z=1.39f+.33f*sinf(y*1.8f+age*11);
 box({x,y,z},{(.58f+1.78f*rnd(j+13))*v,.012f+.011f*v,.012f},j%6?16:23,2.12f*v);
 }}
}
