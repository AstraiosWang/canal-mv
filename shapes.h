int offset[9]={0,132,168};
void discs(){
 for(int count:{20,112}){
 for(int i=0;i<count;i++){
 F u=2*PI*i/count,v=2*PI*(i+1)/count;
 V a{cosf(u),sinf(u),0},b{cosf(v),sinf(v),0};
 for(int j:{-1,1}){
    V n=Z*j;polygon({n,a*.938f+n,b*.938f+n},n);
    polygon({a*.938f+n,b*.938f+n,b+n*.87f,a+n*.87f},a+b+n*2);
 }
 for(auto vert:vector<Vertex>{{a-Z*.87f,a},{b-Z*.87f,b},{b+Z*.87f,b},{a-Z*.87f,a},{b+Z*.87f,b},{a+Z*.87f,a}})mesh.push_back(vert);
 }
 offset[count==20?3:4]=int(mesh.size());
 }
 auto point=[](int i,int j){
 F a=i*2*PI/128,r=j/40.f;
 V dir{cosf(a),sinf(a),0};
 F d=1-r*r;
 return Vertex{dir*r+Z*(d*d),dir*(4*r*d)+Z};
 };
 for(int i=0;i<128;i++)for(int j=0;j<40;j++){
  auto a=point(i,j),b=point(i+1,j),c=point(i+1,j+1),d=point(i,j+1);
  for(auto p:{a,d,c,a,c,b})mesh.push_back(p);
 }
 offset[5]=int(mesh.size());
 // Parametric annulus. Coordinates are fraction of circumference, radial offset, elevation.
 V edge[]={{0,1,.63f},{0,.93f,.91f},{0,.81f,1},{0,-.81f,1},{0,-.93f,.91f},{0,-1,.63f},{0,-1,-.63f},{0,-.85f,-1},{0,.85f,-1},{0,1,-.63f}};
 for(int i=0;i<10;i++){
 auto a=edge[i],b=edge[(i+1)%10];
 V normal=unit(cross(X,b-a));
 // Profile is counterclockwise in YZ. Reverse the cross product for the outside.
 normal=normal*(-1);
 for(int j=0;j<144;j++){
 auto u=X*(j/144.f),v=X*((j+1)/144.f);
 polygon({a+u,b+u,b+v,a+v},normal);
 }
 polygon({{},a,b},X*(-1));polygon({X,X+b,X+a},X);
 }
 for(int i=offset[5];i<mesh.size();i+=3)swap(mesh[i],mesh[i+1]);offset[6]=int(mesh.size());
 auto orb=[](int j,int l){ F a=j*PI/64,b=l*PI/64-PI*.5f; V pt{cosf(a)*cosf(b),sinf(a)*cosf(b),sinf(b)}; return Vertex{pt,pt};};
 for(int i=0;i<128;i++)for(int j=0;j<64;j++){
 auto a=orb(i,j),b=orb(i+1,j),c=orb(i+1,j+1),d=orb(i,j+1);
 for(auto p:{a,b,c,a,c,d})mesh.push_back(p);}
 offset[7]=int(mesh.size());
 // Hexagonal piston head, flat faces with diamond-cut edges.
 for(int i=0;i<6;i++){
    F u=(i+.5f)*PI/3,v=(i+1.5f)*PI/3;
    V a{cosf(u),0,sinf(u)},b{cosf(v),0,sinf(v)};
    for(int sign:{-1,1}){
       V q=Y*sign;
       polygon({q,q+a*.927f,q+b*.927f},q);
       polygon({q+a*.927f,q+b*.927f,q*.82f+b,q*.82f+a},unit(a+b)+q);
    }
    polygon({a-Y*.82f,a+Y*.82f,b+Y*.82f,b-Y*.82f},a+b);
 }
 offset[8]=int(mesh.size());
}
