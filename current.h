// Seven continuous swept ribbons. Five fold along their own length,
// two close the crossbars. The ending's stroke dimensions are the die.
struct Stroke{V center;F width,height,angle,shear;int letter;};
void currentCamera(){
 cam(0,0,13.66f,0,{},36);
 light=.003f;doff=2.3f;bloom=.68f;exposure=.86f;fade=ramp(.035f,.56f);
 lamp={-4,5,5};wide=23;
}
void current(const Stroke *plan){
 auto ease=[](F x){x=sat(x);return x*x*x*(10+x*(6*x-15));};
 auto flow=[&](F a,F b){return ease((t-a)/(b-a));};
 F open=flow(.03f,3.5f),roll=flow(-.81f,5.53f);
 F fan=flow(.79f,3.57f);
 F highlight[7]{};
 for(int j=0;j<18;j++){
    auto e=score.tr['P'].a[48+j];F dt=t-e.t;
    F tone=clamp((e.p-58.f)/17.f,0.f,1.f);
    F p=e.w*ease(dt/.165f)*(1-ease((dt-.18f)/.78f));
    for(int lane=0;lane<7;lane++){
       F q=(lane*.1667f-tone);
       highlight[lane]+=p*expf(-q*q*27);
    }
 }
 struct Rail{V p,w,d;F energy;};
 static constexpr int count=7,slices=400;
 for(int blade=0;blade<count;blade++){
    int glyph[]={0,1,1,2,3,3,4};
    int id=glyph[blade];
    bool tie=blade==2||blade==5;
    F side=(3.f-blade)/3.f;
    F place=flow(1.64f+.11f*id,4.19f+.084f*id);
    F fold=flow(2.97f+.175f*id,5.62f+.103f*id);
    F plane=flow(1.69f,4.1f);
    F seal=flow(4.13f+.17f*id,5.63f+.135f*id);
    F broad=flow(.54f,2.31f);
    F mid=2.117f*(id-2);

    // Knot list in local type coordinates. Each inside and outside
    // corner is shared by its two adjacent segments.
    struct Knot{ F u,x,y;V half;F z;};
    Knot a[8];int n=0;
    F S=plan[0].width*.5f,T=plan[1].width*.5f,A=plan[5].width*.5f;
    F top=plan[0].height*.5f,xx=-plan[0].center.x-4.234f;
    auto knot=[&](F f,F x,F y,F dx,F dy,F z=0){a[n++]={f,x,y,{dx,dy,0},z};};
    if(id==0){
       F b=top-T;
       knot(0,xx,top-.59f,-S,0,.45f);
       knot(.085f,xx,b,-S,-T,.47f);
       knot(.29f,-xx,b,S,-T,.16f);
       knot(.675f,-xx,-b,S,T,-.24f);
       knot(.915f,xx,-b,-S,T,-.21f);
       knot(1,xx,-top+.59f,-S,0,-.13f);
    }else if(tie){
       knot(0,-.50f,-.324f,0,.0995f);knot(1,.50f,-.324f,0,.0995f);
    }else if(id==1||id==3){
       F gap=2*top*(A-.085f)/.626f;
       F ax=.085f+A;
       knot(0,-.711f,-top,-A,0);
       knot(.48f,-ax*.5f,top-.5f*gap,-ax*.5f,.5f*gap);
       knot(.52f,ax*.5f,top-.5f*gap,ax*.5f,.5f*gap);
       knot(1,.711f,-top,A,0);
    }else if(id==2){
       // Both boundaries of the diagonal terminate on the inner
       // edges of the verticals. Cut the outside corners flush.
       F outer=xx+S,inner=xx-S;
       F end=.6825f-.5f*plan[9].width;
       F low=(inner-.5f*plan[9].width)/.6825f*top;
       F dd=.5f*(top-low);
       knot(0,-xx,-top,-S,0);
       knot(.28f,-xx,top-dd,-S,dd,.25f);
       knot(.33f,-(inner+end)*.5f,top-dd,(inner-end)*.5f,dd,.2f);
       knot(.67f,(inner+end)*.5f,-top+dd,(inner-end)*.5f,dd,-.2f);
       knot(.72f,xx,-top+dd,-S,dd,-.25f);
       knot(1,xx,top,-S,0);
    }else{
       knot(0,-xx,top,S,0);knot(.605f,-xx,-top+T,S,T);knot(1,xx+.06f,-top+T,0,T);
    }


    // Work in the lettering plane. Bend the two edges together, then
    // reduce the radius of each corner to the exact title cut.
    F lift=flow(2.62f,4.36f);
    F align=flow(2.74f,4.38f);
    F span=tie?.592f:.865f;
    F gauge=tie?.0995f:.124f;
    F layer=mixF(side*1.25f+.06f,.14f+(tie?-.26f:((id==1||id==3)?.115f:0.f)),lift);
    F settle=flow(3.6f+.085f*id,5.47f+.096f*id);
    // Put a soft crest into each still-travelling length of metal.
    // Stagger the rise across the piano run, keeping both A bars on their own planes.
    const F crest[]={3.2725f,3.5025f,3.655f,3.715f,3.83f};
    F beat=crest[id];
    F shapeIn=flow(beat-1.18f,beat+1.18f);
    F focus=flow(beat-.12f,beat+1.03f);
    F round=1-flow(4.29f+.113f*id,5.49f+.102f*id);
    F exact=flow(4.06f+.096f*id,5.38f+.107f*id);
    if(!id){shapeIn=flow(3.68f,5.39f);exact=shapeIn;}
    V guides[8],edges[8],normals[8];
    for(int j=0;j<n;j++){
       V begin={(2*a[j].u-1)*span,layer-.14f,0};
       V end={a[j].x,a[j].y,0};
       guides[j]=id==0?end:mixV(begin,end,shapeIn);
       if(j)normals[j-1]=unit(cross(Z,guides[j]-guides[j-1]));
    }
    for(int j=0;j<n;j++){
       V m=normals[max(0,j-1)]+normals[min(n-2,j)];
       V bis=m*(2*gauge/max(.01f,mag(m)*mag(m)));
       edges[j]=id==0?a[j].half:mixV(bis,a[j].half,exact);
    }
    auto profile=[&](V* points,F u){
       // Integrate the change of direction over a finite interval.
       V pos=points[0],last={};
       for(int j=0;j<n-1;j++){
          V slope=(points[j+1]-points[j])*(1.f/(a[j+1].u-a[j].u));
          F delta=u-a[j].u;
          F cut=j?min(.126f,.93f*min(a[j].u-a[j-1].u,a[j+1].u-a[j].u)):0;
          F h=j?round*mixF(id==2?.176f:.255f,cut,focus):0;
          F dist=max(0.f,delta);
          if(abs(delta)<h)dist=(delta+h)*(delta+h)*.25f/h;
          pos=pos+(slope-last)*dist;
          last=slope;
       }
       return pos;
    };
    F curl=flow(2.36f,4.39f);
    F sweep=5.28f*curl,phi=-.5f*PI*curl;
    F rx=(1.73f+.78f*curl+2.08f*curl*curl)/max(.00001f,sweep);
    F ry=rx*(1+.184f*curl);
    // Center the visible bounds of the arc throughout the turn.
    // The limits become stationary as each quadrant is completed.
    F left=max(-.5f*PI,phi-.5f*sweep);
    F right=phi+.5f*sweep;
    F upper=max(-PI,phi-.5f*sweep);
    F depth=mixF(side*1.23f,(tie?-.174f:0.f)+.03f,align);
    depth=mixF(depth,.03f,settle);
    auto path=[&](F u)->Rail{
       F length=4.44f+1.04f*open;
       F radius=tie?.706f:.938f;
       F worldX=mixF((2*u-1)*length,mid+(2*u-1)*radius,place);
       F uv=mixF(u,.5f+.5f*worldX/length,flow(1.74f,3.34f));
       F arc=sinf(PI*uv),wv=2*PI*uv;
       F phase=wv*(.94f+.155f*open)-2.77f*roll-.55f;
       F shape=.53f+.47f*arc;
       F width=(.24f+2.32f*arc)*(.66f+.34f*broad);
       F bend=(1.34f*cosf(phase*.76f-.41f)+1.62f-.52f*open)*(1-.66f*plane);
       F x=(2*u-1)*length;
       F y=(.83f+.52f*open)*sinf(phase)*shape+.67f*(uv-.5f);
       F z=1.17f*cosf(phase-.71f);
       F gap=width*(3.f/7.f)*side*(1+.69f*fan);
       V axis={0,cosf(bend),sinf(bend)},normal={0,-sinf(bend),cosf(bend)};
       V skin=V{x,y,z}+axis*gap+normal*(side*.24f*fan*arc);
       V w=axis*(width/14.f*(1-.34f*fan));
       V d=normal*(.016f+.024f*arc);
       F alpha=.26f+.39f*sinf(3.14f*u+.28f*blade);
       V tang={0,cosf(alpha),sinf(alpha)},thick={0,-sinf(alpha),cosf(alpha)};
       w=mixV(w,tang*(tie?.098f:.145f),plane);
       d=mixV(d,thick*.061f,plane);
       V guide=profile(guides,u),edge=profile(edges,u);
       if(id==0){
          // A continuously unrolled ellipse has a nonzero tangent
          // through the entire return, including both terminal strokes.
          F theta=phi+(u-.5f)*sweep;
          V c={(2*u-1)*span,0,0};
          if(sweep>.001f){
             c.x=rx*(sinf(theta)-.5f*(sinf(left)+sinf(right)));
             c.y=ry*(2*sinf(theta*.5f)*sinf(theta*.5f)-sinf(upper*.5f)*sinf(upper*.5f));
          }
          c.y+=(layer-.14f)*(1-.67f*curl);
          V lateral=unit(V{-ry*sinf(theta),rx*cosf(theta),0});
          guide=mixV(c,guide,shapeIn);
          edge=mixV(lateral*gauge,edge,shapeIn);
       }
       V target=V{mid,.14f,depth}+guide;
       target.x+=(1-align)*(2*u-1)*(radius-span);
       target.y+=(1-align)*.22f*sinf(PI*u+mid);
       F gather=place+(1-place)*flow(2.39f,3.655f+.041f*id-(id==4?.052f:0.f));
       F rise=place+(1-place)*flow(2.78f,4.25f+.063f*id);
       V position=mixV(skin,target,rise);
       // Keep the overlapping bands in depth order while the tips pass.
       F spacing=side*.62f*flow(2.38f,3.12f)*(1-flow(3.14f,3.89f));
       position.x=mixF(skin.x,target.x,gather);
       position.y+=(1-rise)*(guide.y-(layer-.14f))*flow(2.335f,3.33f);
       // Clear room for the returning tip and the second A.
       F split=flow(2.57f,3.41f)*(1-flow(3.41f,4.34f));
       if(id==4)position.y-=split*.172f*(1-u);
       if(id==3)position.y+=split*(tie?.038f:.091f);
       // Compensate perspective so depth spacing cannot nudge the lettering.
       F scale=1-spacing/(13.66f-position.z);
       position.x*=scale;position.y*=scale;position.z+=spacing;
       F seat=flow(2.58f,3.62f+.132f*id);
       w=mixV(w,edge,seat);
       d=mixV(d,Z*.074f,seat);
       return {position,w,d,(.67f*highlight[blade]+.32f*expf(-26.f*(uv-roll)*(uv-roll)))*(.32f+.68f*arc)*(1-fold)};
    };
    Rail out[slices+1];
    for(int j=0;j<=slices;j++)out[j]=path(j/F(slices));
    auto at=[&](int j){return out[j];};
    F separate=fan;

    struct Cross{F h,d;};
    Cross edge[]={{-1,-.58f},{-1,.58f},{-.88f,1},{.88f,1},{1,.58f},{1,-.58f},{.88f,-1},{-.88f,-1}};
    F bevel=.00006f+.149f*smooth(separate*4);
    for(int j:{2,7})edge[j].h=-1+(blade==0?.14f:bevel);
    for(int j:{3,6})edge[j].h=1-(blade==count-1?.14f:bevel);
    for(auto &corner:edge){
      F a=1-seal*.9997f;
      if(abs(corner.h)<1)corner.h=copysignf(1-(1-abs(corner.h))*a,corner.h);
      if(abs(corner.d)<1)corner.d=copysignf(1-(1-abs(corner.d))*a,corner.d);
    }
    Rail prev=at(0),last=prev;
    for(int k=0;k<=slices;k++){
      F u=k/F(slices);
      Rail rail=last,next=k==slices?last:at(k+1);
      {
       auto point=[&](const Rail&r,int i){auto c=edge[i];return r.p+r.w*c.h+r.d*c.d;};
       auto vertex=[&](const Rail&r,const Rail&before,const Rail&after,int i,int j,int id,F q){
         V a=point(r,i),b=point(r,j);
         V tangent=point(after,id)-point(before,id);
         V n=unit(cross(tangent,b-a));
         auto c=edge[id];
         F v=(blade+.5f+.5f*c.h)/count;
         F face=i==2?0:i==6?1:2;
         return Loft{point(r,id),n,{q,v,c.h,r.energy},{seal,face,r.energy,-7}};
       };
       static Loft cache[8][2];
       auto tri=[](Loft a,Loft b,Loft c){leaves.push_back(a);leaves.push_back(b);leaves.push_back(c);};
       for(int i=0;i<8;i++){
         int j=(i+1)%8;
         Loft a=vertex(rail,prev,next,i,j,i,u),b=vertex(rail,prev,next,i,j,j,u);
         if(k&&(mag(rail.w)>.00002f||mag(prev.w)>.00002f)){
           Loft c=cache[i][0],d=cache[i][1];
           tri(c,a,b);tri(c,b,d);
         }
         cache[i][0]=a;cache[i][1]=b;
         if((k==0||k==slices)&&mag(rail.w)>.00002f){
           auto mid=a;mid.p=rail.p;
           a.n=b.n=mid.n=unit(cross(rail.w,rail.d))*(k?1.f:-1.f);
           a.kind=b.kind=mid.kind={seal,2,0,-7};
           if(k)tri(mid,b,a);else tri(mid,a,b);
         }
       }
      }
      prev=rail;last=next;
    }
 }
}
