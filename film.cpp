#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <cstdio>
#include <vector>
#include <array>
#include <fstream>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <io.h>
#include <fcntl.h>
using namespace std;
using namespace DirectX;
using F=float; using V=XMFLOAT3;using Q=XMFLOAT4;
const F PI=3.14159265f,END=239.07694f;
F sat(F x){return clamp(x,0.f,1.f);}
F smooth(F x){x=sat(x);return x*x*(3-2*x);}
F lerp(F a,F b,F u){return a+(b-a)*u;}
V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
V operator-(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
V operator*(V a,float b){return {a.x*b,a.y*b,a.z*b};}
F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
F mag(V a){return sqrtf(dot(a,a));}
V unit(V a){return a*(1/max(.000001f,mag(a)));}
F rnd(int i){unsigned a=unsigned(i)*0x45d9f3bu+7291u;a=(a^(a>>16))*0x45d9f3bu;a=(a^(a>>16))*0x45d9f3bu;return ((a^(a>>16))&0xffff)/65535.f;}
V X{1,0,0},Y{0,1,0},Z{0,0,1};
Q pack(V v,F w){return {v.x,v.y,v.z,w};}
struct Inst{Q p,x,y,z,d;};
struct Params{XMFLOAT4X4 proj,light;Q eye,sun,dim,beat,amb,aim,extra,scan,glass;}pa;
struct Vertex{V pos,normal;};
vector<Inst> dataI;
vector<Vertex> mesh;
void polygon(vector<V> p,V n){
 for(int i=1;i+1<p.size();i++){
 V a=p[0],b=p[i],c=p[i+1];if(dot(cross(b-a,c-a),n)<0)swap(b,c);
 for(V v:{a,b,c})mesh.push_back({v,unit(n)});
 }
}
void makeMesh(bool flat){
 V ax[]={X,Y,Z};for(int i=0;i<3;i++){
 V a=ax[i],b=ax[(i+1)%3],c=ax[(i+2)%3];
 for(int j:{-1,1}){
 V n=a*j;polygon({n+b+c,n-b+c,n-b-c,n+b-c},n);
 if(flat)continue;
 for(int k:{-1,1}){V m=b*k;polygon({n+m+c,n+m-c,n+m-c,n+m+c},n+m);}
 }}
 if(!flat)for(int i:{-1,1})for(int j:{-1,1})for(int k:{-1,1})polygon({X*i+Y*j+Z*k,X*i+Y*j+Z*k,X*i+Y*j+Z*k},X*i+Y*j+Z*k);
}
// coordinates encode bevels by a sign and an inset flag
void chamfer(){
 auto tri=[](V a,V b,V c,V n){
 if(dot(cross(b-a,c-a),n)<0)swap(b,c);
 for(auto v:{a,b,c})mesh.push_back({v,unit(n)});
 };
 V ax[]={X,Y,Z};
 for(int i=0;i<3;i++){
 V a=ax[i],b=ax[(i+1)%3],c=ax[(i+2)%3];
 for(int j:{-1,1}){
 V n=a*j;V m=n*2;
 tri(m+b+c,m-b+c,m-b-c,n);tri(m+b+c,m-b-c,m+b-c,n);
 for(int k:{-1,1}){
 V d=b*k,p=m+d,q=n+d*2;
 tri(p+c,p-c,q-c,n+d);tri(p+c,q-c,q+c,n+d);
 }}}
 for(int i:{-1,1})for(int j:{-1,1})for(int k:{-1,1}){
 V p=X*i+Y*j+Z*k;tri(p+X*i,p+Y*j,p+Z*k,p);
 }}
#include "shapes.h"
void ck(HRESULT hr){if(FAILED(hr)){fprintf(stderr,"Error %x\n",hr);exit(2);}}
ID3D11Device*dev;ID3D11DeviceContext*ctx;
ID3DBlob* compile(const char*name,const char*model){
 ID3DBlob*b=nullptr,*err=nullptr;
 HRESULT r=D3DCompileFromFile(L"optic.hlsl",nullptr,nullptr,name,model,D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&b,&err);
 if(err){fprintf(stderr,"%s\n",(char*)err->GetBufferPointer());err->Release();}ck(r);return b;
}
ID3D11VertexShader*vs(const char*n,ID3DBlob**ptr=nullptr){
 auto b=compile(n,"vs_5_0");ID3D11VertexShader*s;ck(dev->CreateVertexShader(b->GetBufferPointer(),b->GetBufferSize(),0,&s));if(ptr)*ptr=b;else b->Release();return s;
}
ID3D11PixelShader*ps(const char*n){
 auto b=compile(n,"ps_5_0");ID3D11PixelShader*s;ck(dev->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),0,&s));b->Release();return s;
}
struct Target{
 ID3D11Texture2D*t;ID3D11RenderTargetView*r=nullptr;ID3D11ShaderResourceView*s=nullptr;ID3D11DepthStencilView*d=nullptr;
 int w,h;
 void create(int x,int y,DXGI_FORMAT fmt,bool cpu=false){
 w=x;h=y;bool depth=fmt==DXGI_FORMAT_R32_TYPELESS;
 D3D11_TEXTURE2D_DESC desc{};desc.Width=x;desc.Height=y;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=fmt;
 if(cpu){desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;}
 else desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|(depth?D3D11_BIND_DEPTH_STENCIL:D3D11_BIND_RENDER_TARGET);
 ck(dev->CreateTexture2D(&desc,nullptr,&t));if(cpu)return;
 if(depth){
 D3D11_DEPTH_STENCIL_VIEW_DESC dd{};dd.Format=DXGI_FORMAT_D32_FLOAT;dd.ViewDimension=D3D11_DSV_DIMENSION_TEXTURE2D;
 ck(dev->CreateDepthStencilView(t,&dd,&d));
 D3D11_SHADER_RESOURCE_VIEW_DESC sd{};sd.Format=DXGI_FORMAT_R32_FLOAT;sd.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;sd.Texture2D.MipLevels=1;
 ck(dev->CreateShaderResourceView(t,&sd,&s));
 }else{ck(dev->CreateRenderTargetView(t,nullptr,&r));ck(dev->CreateShaderResourceView(t,nullptr,&s));}
 }
 void bind(ID3D11DepthStencilView*dep=nullptr){
 D3D11_VIEWPORT vp{0,0,float(w),float(h),0,1};ctx->RSSetViewports(1,&vp);
 ctx->OMSetRenderTargets(r?1:0,&r,dep?dep:d);
 if(dep||d)ctx->ClearDepthStencilView(dep?dep:d,D3D11_CLEAR_DEPTH,1,0);
 }
}shadow,depth,scene,blur,flare,result,sideA,sideB,sideC,stage[4];
ID3D11Buffer *vbo,*ibo,*params;
ID3D11VertexShader *basic,*cast,*full;
ID3D11PixelShader *joinPS,*env,*shade,*fx,*pre,*glow;
ID3D11InputLayout*layout,*leafLayout;
struct Loft{V p,n;Q uv,kind;};
vector<Loft> leaves;
const int maxLeaf=480000;
ID3D11Buffer *skin;
ID3D11RasterizerState*solid,*quad;
const int MAXINST=52000;
int W,H,A,B;vector<unsigned char>pic;
ID3D11Buffer* buffer(UINT sz,UINT flags,void*origin=nullptr){
 D3D11_BUFFER_DESC d{};d.ByteWidth=sz;d.BindFlags=flags;
 if(!origin){d.Usage=D3D11_USAGE_DYNAMIC;d.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;}
 D3D11_SUBRESOURCE_DATA init{origin,0,0};ID3D11Buffer*r;
 ck(dev->CreateBuffer(&d,origin?&init:nullptr,&r));return r;
}
void fillbuf(ID3D11Buffer*b,const void*src,size_t n){
 D3D11_MAPPED_SUBRESOURCE d;ck(ctx->Map(b,0,D3D11_MAP_WRITE_DISCARD,0,&d));memcpy(d.pData,src,n);ctx->Unmap(b,0);
}
void init(int w,F scale){
 W=w;H=w*9/16;A=round(W*scale);B=round(H*scale);pic.resize(W*H*4);
 ck(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,0,0,nullptr,0,D3D11_SDK_VERSION,&dev,nullptr,&ctx));
 shadow.create(3072,3072,DXGI_FORMAT_R32_TYPELESS);depth.create(A,B,DXGI_FORMAT_R32_TYPELESS);
 scene.create(A,B,DXGI_FORMAT_R16G16B16A16_FLOAT);blur.create(W/3,H/3,DXGI_FORMAT_R16G16B16A16_FLOAT);flare.create(W/3,H/3,DXGI_FORMAT_R16G16B16A16_FLOAT);
 sideA.create(W,H,DXGI_FORMAT_R8G8B8A8_UNORM);sideB.create(W,H,DXGI_FORMAT_R8G8B8A8_UNORM);sideC.create(W,H,DXGI_FORMAT_R8G8B8A8_UNORM);
 result.create(W,H,DXGI_FORMAT_R8G8B8A8_UNORM);
 for(auto&s:stage)s.create(W,H,DXGI_FORMAT_R8G8B8A8_UNORM,true);
 chamfer();makeMesh(true);discs();vbo=buffer(mesh.size()*sizeof(Vertex),D3D11_BIND_VERTEX_BUFFER,mesh.data());
 ibo=buffer(MAXINST*sizeof(Inst),D3D11_BIND_VERTEX_BUFFER);params=buffer(sizeof(pa),D3D11_BIND_CONSTANT_BUFFER);
 ID3DBlob*blob;basic=vs("mainVS",&blob);cast=vs("sunVS");full=vs("postVS");
 env=ps("environment");shade=ps("lit");pre=ps("small");glow=ps("bloom");fx=ps("post");joinPS=ps("joinPS");
 D3D11_INPUT_ELEMENT_DESC e[7]={{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},{"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0}};
 for(int j=0;j<5;j++)e[j+2]={"MATRIX",UINT(j),DXGI_FORMAT_R32G32B32A32_FLOAT,1,UINT(j*16),D3D11_INPUT_PER_INSTANCE_DATA,1};
 ck(dev->CreateInputLayout(e,7,blob->GetBufferPointer(),blob->GetBufferSize(),&layout));
 for(int j=2;j<=6;j++){
    e[j].InputSlot=0;e[j].AlignedByteOffset=j==3?24:40;
    e[j].InputSlotClass=D3D11_INPUT_PER_VERTEX_DATA;e[j].InstanceDataStepRate=0;
 }
 ck(dev->CreateInputLayout(e,7,blob->GetBufferPointer(),blob->GetBufferSize(),&leafLayout));blob->Release();
 skin=buffer(maxLeaf*sizeof(Loft),D3D11_BIND_VERTEX_BUFFER);
 D3D11_RASTERIZER_DESC rd{};rd.FillMode=D3D11_FILL_SOLID;rd.CullMode=D3D11_CULL_BACK;rd.FrontCounterClockwise=TRUE;rd.DepthClipEnable=TRUE;
 ck(dev->CreateRasterizerState(&rd,&solid));rd.CullMode=D3D11_CULL_NONE;ck(dev->CreateRasterizerState(&rd,&quad));
 D3D11_SAMPLER_DESC sm{};sm.AddressU=sm.AddressV=sm.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;sm.MaxLOD=10;sm.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;
 ID3D11SamplerState*sam[2];ck(dev->CreateSamplerState(&sm,&sam[0]));sm.Filter=D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;sm.ComparisonFunc=D3D11_COMPARISON_LESS_EQUAL;ck(dev->CreateSamplerState(&sm,&sam[1]));ctx->PSSetSamplers(0,2,sam);
 ctx->VSSetConstantBuffers(0,1,&params);ctx->PSSetConstantBuffers(0,1,&params);
}
void draw(Target&rt,int bevels){
 fillbuf(params,&pa,sizeof(pa));
 ID3D11Buffer*bs[]={vbo,ibo};UINT strides[]={sizeof(Vertex),sizeof(Inst)},offs[]={0,0};
 ctx->IASetVertexBuffers(0,2,bs,strides,offs);ctx->IASetInputLayout(layout);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
 ID3D11ShaderResourceView*none[4]={};ctx->PSSetShaderResources(0,4,none);ctx->RSSetState(solid);
 int bounds[9]={0,bevels,bevels,bevels,bevels,bevels};
 auto it=dataI.begin()+bevels;
 for(int g=0;g<7;g++){
   it=partition(it,dataI.end(),[g](const Inst&v){return int(-v.d.w)==g;});bounds[g+2]=int(it-dataI.begin());
 }
 if(!dataI.empty())fillbuf(ibo,dataI.data(),sizeof(Inst)*dataI.size());
 if(leaves.size()>maxLeaf)throw runtime_error("loft buffer exceeded");
 if(!leaves.empty())fillbuf(skin,leaves.data(),UINT(leaves.size()*sizeof(Loft)));
 auto geom=[&](){
    if(!leaves.empty()){
       UINT stride=sizeof(Loft);ctx->IASetInputLayout(leafLayout);
       ctx->IASetVertexBuffers(0,1,&skin,&stride,offs);
       ctx->Draw((UINT)leaves.size(),0);
       ctx->IASetInputLayout(layout);ctx->IASetVertexBuffers(0,2,bs,strides,offs);
    }
    for(int g=0;g<8;g++)if(bounds[g]<bounds[g+1])ctx->DrawInstanced(offset[g+1]-offset[g],bounds[g+1]-bounds[g],offset[g],bounds[g]);};
 shadow.bind();ctx->VSSetShader(cast,0,0);ctx->PSSetShader(nullptr,0,0);geom();
 scene.bind();ctx->RSSetState(quad);ctx->IASetInputLayout(nullptr);ctx->VSSetShader(full,0,0);ctx->PSSetShader(env,0,0);ctx->Draw(3,0);
 scene.bind(depth.d);ctx->RSSetState(solid);ctx->IASetInputLayout(layout);
 ctx->VSSetShader(basic,0,0);ctx->PSSetShader(shade,0,0);ctx->PSSetShaderResources(0,1,&shadow.s);geom();
 ctx->RSSetState(quad);ctx->IASetInputLayout(nullptr);ctx->VSSetShader(full,0,0);
 blur.bind();ctx->PSSetShaderResources(1,1,&scene.s);ctx->PSSetShader(pre,0,0);ctx->Draw(3,0);
 flare.bind();ctx->PSSetShaderResources(2,1,&blur.s);ctx->PSSetShader(glow,0,0);ctx->Draw(3,0);
 rt.bind();ctx->PSSetShaderResources(3,1,&flare.s);ctx->PSSetShader(fx,0,0);ctx->Draw(3,0);

}
// Integrate the fast polished edges over a 162-degree shutter.
vector<int> samples;
void emit(int i){
 D3D11_MAPPED_SUBRESOURCE r;auto t=stage[i%4].t;ck(ctx->Map(t,0,D3D11_MAP_READ,0,&r));
 for(int j=0;j<H;j++)memcpy(pic.data()+j*W*4,(char*)r.pData+j*r.RowPitch,W*4);
 ctx->Unmap(t,0);
 if(samples[i]){
    static vector<unsigned short> sum(pic.size());
    if(samples[i]==1)for(size_t j=0;j<pic.size();j++)sum[j]=pic[j];
    else for(size_t j=0;j<pic.size();j++)sum[j]+=pic[j];
    if(samples[i]!=5)return;
    for(size_t j=0;j<pic.size();j++)pic[j]=(sum[j]+2)/5;
 }
 if(fwrite(pic.data(),1,pic.size(),stdout)!=pic.size())exit(8);
}
#include "music.h"
#include "space.h"
#include "splice.h"
int main(int argc,char**argv){
 if(argc!=4){cerr<<"usage: score.exe width scale times.txt"<<endl;return 2;}
 _setmode(_fileno(stdout),_O_BINARY);init(atoi(argv[1]),atof(argv[2]));score.load();dataI.reserve(MAXINST);
 ifstream in(argv[3]);double a,b;vector<F> ts;
 while(in>>a>>b){if(b==0){ts.push_back(a);samples.push_back(0);}else for(int k=0;k<round((b-a)*60);k++){
    double mid=a+(k+.5)/60.;
    if(mid<6.18){
      for(int j=0;j<5;j++){
        ts.push_back(mid+(j-2)*.09/60.);
        samples.push_back(j+1);
      }
    }else{ts.push_back(mid);samples.push_back(0);}
 }}
 auto start=chrono::steady_clock::now();int peak=0;
 for(int i=0;i<ts.size();i++){
 project(ts[i],peak);
 ctx->CopyResource(stage[i%4].t,result.t);
 if(i>=3)emit(i-3);
 if(i%1200==1199||i+1==ts.size())fprintf(stderr,"%d/%zu %.1f fps / max %d\n",i+1,ts.size(),(i+1)/chrono::duration<double>(chrono::steady_clock::now()-start).count(),peak);
 }
 for(int i=max(0,int(ts.size())-3);i<ts.size();i++)emit(i);
}
