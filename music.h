
struct Event{
 F t=-100,d=.01,w=0;int p=0,v=1,id=0;char ch=0;
 F age(F now)const{return now-t;}
};
struct Track{
 vector<Event> a;
 Track(){for(int j=0;j<48;j++)a.push_back({});}
 int at(F t)const{return int(upper_bound(a.begin(),a.end(),t,[](F z,const Event&e){return z<e.t;})-a.begin()-1);}
};
struct Shot{F t; char s;int v;};
struct Score{
 Track tr[128];vector<Shot>shots;vector<array<float,6>> amp;
 void load(){
  ifstream f("data/score.txt");Event e;
  while(f>>e.ch>>e.t>>e.w>>e.d>>e.p>>e.v){auto&l=tr[int(e.ch)].a;e.id=int(l.size())-48;l.push_back(e);}
  ifstream c("data/cuts.dat");Shot z;while(c>>z.t>>z.s>>z.v)shots.push_back(z);
  shots.push_back({END+.1,'J',0});
  ifstream a("data/amps.bin",ios::binary|ios::ate);if(!a || a.tellg()<24 || a.tellg()%24)throw runtime_error("invalid data/amps.bin");size_t n=size_t(a.tellg());amp.resize(n/24);a.seekg(0);a.read((char*)amp.data(),n);
  if(shots.size()<100 || tr['K'].a.size()<100||amp.size()<47000)throw runtime_error("missing score data");
 }
 F power(F t,int i)const{if(t<0||t>=END-.006)return 0.;F z=t*200;int j=int(z);return lerp(amp[j][i],amp[j+1][i],z-j);}
} score;
