struct Swap{F t,d;int type; F bias=0;int skip=0;};
void project(F t,int&peak){
 auto sceneAt=[&](int which,Target&rt,int lens=0){
  leaves.clear();dataI.clear();World w;w.lens=lens;w.run(t,which);
  peak=max(peak,(int)dataI.size());if((dataI.empty()&&leaves.empty())||dataI.size()>=MAXINST)exit(7);
  auto tail=partition(dataI.begin(),dataI.end(),[](const Inst&v){return v.d.w>0;});
  draw(rt,int(tail-dataI.begin()));
 };
 // Transitions run both scenes at the actual time. No frozen outgoing frame and no audio retiming.
 if(t>=75.23f&&t<87.94f){
   auto r=[&](F a,F b){return smooth((t-a)/(b-a));};
   F hi=.40f*r(77.49f,77.96f)-.106f*r(79.73f,80.51f)+.22f*r(82.5f,83.15f)-.514f*r(83.92f,84.96f);
   F lo=.286f*r(80.16f,80.61f)-.085f*r(82.44f,83.15f)+.799f*r(84.09f,85.56f)-r(86.29f,87.16f);
   sceneAt(-1,sideA,1);
   if(hi>.00001f)sceneAt(-1,sideB,2);
   if(lo>.00001f)sceneAt(-1,sideC,3);
   pa.scan={max(0.f,hi),7,max(0.f,lo),.086f*cosf((t-77)*.68f)};
   fillbuf(params,&pa,sizeof(pa));result.bind();
   ID3D11ShaderResourceView*layers[]={sideA.s,sideB.s,sideC.s};
   ctx->PSSetShaderResources(4,3,layers);ctx->PSSetShader(joinPS,0,0);ctx->Draw(3,0);
   ID3D11ShaderResourceView*clear[3]={};ctx->PSSetShaderResources(4,3,clear);return;
 }
 static Swap table[]={
 {15.69f,1.54f,1,.20f,1},
 {23.542f,1.05f,1,-.038f},{29.079f,1.97f,12,-.64f},{30.925f,1.44f,6,.066f},{38.31f,1.74f,8,.07f},{45.231f,1.91f,1,.26f,1},
 {98.31f,1.33f,8,-.041f},{115.844f,1.19f,8,.103f},{132.462f,1.92f,8,-.39f},{134.31f,1.42f,1,.21f},
 {145.386f,1.84f,13,-.54f},{149.077f,1.96f,14,-.065f},
 {164.866f,1.36f,3,-.07f},{176.546f,1.34f,5,-.35f},
 {178.616f,1.48f,1,.049f}};
 for(auto s:table){
 F h=(t-s.t-s.bias)/s.d+.5f;if(h<0||h>=1)continue;
 int j=1;while(score.shots[j].t<s.t-.001f)j++;
 sceneAt(j-1,sideA);sceneAt(j+s.skip,sideB);
 pa.scan={h,F(s.type),s.t,0};fillbuf(params,&pa,sizeof(pa));
 result.bind();
 ID3D11ShaderResourceView*layers[]={sideA.s,sideB.s};
 ctx->PSSetShaderResources(4,2,layers);ctx->PSSetShader(joinPS,0,0);ctx->Draw(3,0);
 ID3D11ShaderResourceView*clear[2]={};ctx->PSSetShaderResources(4,2,clear);
 return;
 }
 sceneAt(-1,result);
}
