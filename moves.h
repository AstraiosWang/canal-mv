F ramp(F start,F finish)const{return smooth((t-start)/(finish-start));}
F interval(F a,F b,F c,F d)const{return ramp(a,b)*(1-ramp(c,d));}
F mixF(F a,F b,F x){return a+(b-a)*x;}
V mixV(V a,V b,F x){return a+(b-a)*x;}
// Small anticipation offsets only the mechanical travel. Colour accents enter at the measured onset.
F response(char ch,F note,F spread,F lag=0,F up=.085f,F decay=.34f)const{
 const auto &tr=score.tr[(int)ch];F best=0;
 for(int j=min(idx[ch]+1,int(tr.a.size())-1);j>=max(0,idx[ch]-26);j--){
 auto &e=tr.a[j];F a=t-e.t-lag;
 if(a>2.4f)break;
 if(a<-.019f)continue;
 F d=(note-e.p)/spread;if(fabs(d)>3)continue;
 F base=smooth((a+.019f)/up);
 F curve=base*(.72f+.28f*expf(-max(0.f,a-up)*7))*(1-smooth((a-max(up,e.d))/decay));
 best=max(best,curve*e.w*expf(-d*d));
 }
 return best;
}
F stroke(char ch,F tau=.13f)const{
 F z=0;
 for(int i=0;i<7;i++){auto e=hit(ch,i);F a=(t-e.t)/tau;if(a>8)break;z=max(z,a*expf(1-a)*e.w);}
 return z;
}
void polish(){
 split=delta=stagger=0;
 if((sec=='D'&&t<=89.34f)||sec=='H'||sec=='I'||sec=='J'){
 k*=.32f;g*=.25f;n=0;
 }
 if(sec=='G'&&!exterior()){
 F p=t-149.077f;
 cam(.093f*sinf(p*.62f),.079f*cosf(p*.64f),8.46f+1.33f*cosf(p*.47f),.31f*sinf(.69f*p)+.084f*p,{.31f*sinf(p),.16f*cosf(p*.67f),-3.74f},62+3.2f*sinf(p*.71f));
 }
}
