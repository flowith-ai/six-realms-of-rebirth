#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#include "realms.h"
#include <chrono>
#include <unistd.h>
typedef struct {V v;float w;} Q;
struct Push{Q p,r,u,f,pp,pr,pu,pf,meta,realm,sun,sky,dusk,fog,gate;};
static_assert(sizeof(Q)==16 && sizeof(Vertex)==32);
struct Light {float s;V sky,lum,fog;float density,pitch,yaw;};
Light lights[]={
 {-1200,{.13,.19,.25},{1,.76,.42},{.44,.46,.48},.0029,.173,.29},
 {-666,{.21,.34,.427},{1,.813,.526},{.73,.692,.535},.00323,.119,.177},
 {-246,{.18,.261,.298},{1,.806,.531},{.62,.52,.36},.00382,.085,-.21},
 {112,{.083,.132,.184},{1,.769,.514},{.224,.294,.353},.0031,.173,-.43},
 {463,{.048,.093,.163},{1,.8,.596},{.197,.264,.31},.00212,.302,-.15},
 {829,{.063,.116,.166},{1,.774,.49},{.211,.246,.30},.00355,.284,.145},
 {1141,{.050,.092,.125},{1,.55,.32},{.14,.184,.211},.00431,.115,.29},
 {1532,{.02,.045,.085},{1,.483,.21},{.093,.126,.158},.00611,.112,.18},
 {2016,{.03,.07,.108},{1,.584,.334},{.145,.199,.204},.00722,.144,.16},
 {2300,{.038,.145,.183},{.746,1,1},{.041,.205,.249},.01031,.536,.287},
 {2936,{.05,.188,.202},{.8,1,.986},{.046,.186,.198},.0112,.383,-.22},
 {3160,{.212,.111,.08},{1,.523,.263},{.368,.176,.083},.0062,.12,-.23},
 {3674,{.25,.12,.071},{1,.577,.241},{.421,.204,.104},.0065,.105,.15},
 {4067,{.105,.046,.052},{1,.364,.121},{.19,.087,.058},.0053,.189,.12},
 {4520,{.057,.047,.077},{1,.46,.19},{.208,.077,.042},.00468,.14,-.16},
 {4884,{.104,.144,.195},{1,.623,.27},{.35,.24,.16},.0041,.08,.19},
 {5157,{.143,.21,.245},{1,.73,.353},{.538,.481,.39},.0028,.16,.27},
 {5350,{.13,.19,.25},{1,.76,.42},{.44,.46,.48},.0029,.173,.29},
};
Push makePush(float t,int w,int h){
 Lens a=lens(t),b=lens(t-.0167f);int n=0;
 while(n+2<int(size(lights))&&a.track>lights[n+1].s)n++;
 auto j=lights[n],k=lights[n+1];float f=ss(j.s,k.s,a.track),aspect=w/float(h);
 auto vec=[&](V u,V v){return mixv(u,v,f);};
 auto num=[&](float u,float v){return mixv(u,v,f);};
 V sun=unit(along(a.track)+across(a.track)*num(j.yaw,k.yaw)+Y*num(j.pitch,k.pitch));
 if(t<4.22)sun=unit(mixv(unit(V{.125,.265,1}),sun,ss(2.97,4.22,t)));
 if(t>51.9)sun=unit(mixv(sun,unit(V{.125,.265,1}),ss(51.9,54,t)));
 float valley=ss(3.27,4.02,t)*(1-ss(7.14,10.52,t));
 sun=unit(mixv(sun,unit(V{.707,.063,1}),valley));
 // Let the existing geometry eclipse the directional sun, in perspective.
 if(t>13.72f&&t<17.94f){
   Station god(935);
   V aim=god(6.f+(686.f-960.f)*.4f+(t-15.81f)*29.f,204.6f,1.8f);
   sun=unit(mixv(sun,unit(aim-a.pos),ss(13.72f,15.56f,t)*ss(17.94f,16.13f,t)*.981f));
 }
 float isSpace=max(ss(3.82,2.18,t),ss(54.53,57.45,t));
 float goldRays=ss(27,17,t)*(1-ss(10,13,t)*.45f);
 return {{a.pos,a.fov},{a.right,aspect},{a.up,t},{a.forward,a.wet},{b.pos,b.fov},{b.right,b.speed},{b.up,0},{b.forward,0},
 {{float(w),float(h),isSpace},a.speed},{{a.track,a.outer,num(j.density,k.density)},goldRays},
 {sun,valley},{mixv(vec(j.sky,k.sky),V{.119,.239,.389},valley),0},{vec(j.lum,k.lum),0},{mixv(vec(j.fog,k.fog),V{.538,.652,.751},valley),0},{world(sd(3.95f)),outerTrack(t)}};
}
static void must(bool cond,NSString* msg){if(!cond){fprintf(stderr,"%s\n",msg.UTF8String);exit(3);}}
id<MTLDevice> dev;id<MTLLibrary> lib;
#include "titles.h"
#include "layers.h"
id<MTLTexture> texture(int w,int h,MTLPixelFormat fmt,bool mips=false,bool read=false){
 MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:mips];
 d.storageMode=read?MTLStorageModeShared:MTLStorageModePrivate;
 d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|((read)?MTLTextureUsageShaderWrite:MTLTextureUsageUnknown);
 id<MTLTexture> t=[dev newTextureWithDescriptor:d];must(t!=nil,@"texture");return t;
}
id<MTLRenderPipelineState> shader(NSString* vert,NSString* frag,bool transparent=false,bool lights=false,bool mirror=false){
 MTLRenderPipelineDescriptor *d=[MTLRenderPipelineDescriptor new];
 d.vertexFunction=[lib newFunctionWithName:vert];d.fragmentFunction=[lib newFunctionWithName:frag];
 d.rasterSampleCount=mirror?1:2;d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA16Float;d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 if(lights)d.inputPrimitiveTopology=MTLPrimitiveTopologyClassPoint;
 if(transparent||lights){
  auto c=d.colorAttachments[0];
  c.blendingEnabled=YES;
  c.sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;
  c.destinationRGBBlendFactor=lights?MTLBlendFactorOne:MTLBlendFactorOneMinusSourceAlpha;
  // The film pass stores camera depth in alpha. Keep the depth of the opaque surface below.
  c.sourceAlphaBlendFactor=MTLBlendFactorZero;
  c.destinationAlphaBlendFactor=MTLBlendFactorOne;
 }
 NSError *e=nil;auto state=[dev newRenderPipelineStateWithDescriptor:d error:&e];must(state!=nil,e.localizedDescription);return state;
}
int main(int argc,char**argv){
 @autoreleasepool{
 if(argc<5)return 1;
 int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),last=atoi(argv[4]),step=argc>5?atoi(argv[5]):1;
 if(w<64||h<36||w>4096||h>1716||first<0||last>1801||step<1)return 1;
 dev=MTLCreateSystemDefaultDevice();must(dev!=nil,@"Metal unavailable");
 id<MTLCommandQueue> queue=[dev newCommandQueue];
 NSError *e=nil;
 NSString *s=[NSString stringWithContentsOfFile:@"rain.metal" encoding:NSUTF8StringEncoding error:&e];must(s!=nil,e.localizedDescription);
 NSString *extra=[NSString stringWithContentsOfFile:@"titles.metal" encoding:NSUTF8StringEncoding error:&e];must(extra!=nil,e.localizedDescription);
 s=[s stringByReplacingOccurrencesOfString:@"// TITLE_FUNCTIONS" withString:extra];
 NSString *studio=[NSString stringWithContentsOfFile:@"studio.metal" encoding:NSUTF8StringEncoding error:&e];must(studio!=nil,e.localizedDescription);
 s=[s stringByReplacingOccurrencesOfString:@"// STUDIO" withString:studio];
 for(NSString* part in @[@"lake",@"craft"]){
   NSString *unit=[NSString stringWithContentsOfFile:[part stringByAppendingString:@".metal"] encoding:NSUTF8StringEncoding error:&e];must(unit!=nil,e.localizedDescription);
   s=[s stringByReplacingOccurrencesOfString:[@"// MODULE " stringByAppendingString:part] withString:unit];
 }
 lib=[dev newLibraryWithSource:s options:nil error:&e];must(lib!=nil,e.localizedDescription);
 const bool idAudit=getenv("MATERIAL_AUDIT")!=nullptr;
 const char* cut=getenv("LOTUS_EDITION");
 if(cut&&string(cut)!="lotus"&&string(cut)!="bronze")return 2;
 inscribedCut=cut&&string(cut)=="bronze";
 fprintf(stderr,"wheel %s\n",inscribedCut?"bronze":"lotus");
 auto filaments=shader(@"goldVS",@"goldPS",true,true);
 auto cascade=shader(@"solidVS",@"solidPS",true);
 auto atmosphere=shader(@"solidVS",@"vaporPS",true);
 auto solid=shader(@"solidVS",@"solidPS"),sky=shader(@"skyVS",@"skyPS");
 id<MTLComputePipelineState> print=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"printFilm"] error:&e];must(print!=nil,e.localizedDescription);
 auto loader=[[MTKTextureLoader alloc] initWithDevice:dev];
 NSURL* url=[NSURL fileURLWithPath:@"assets/wheel.jpg"];
 id<MTLTexture> carving=[loader newTextureWithContentsOfURL:url options:@{MTKTextureLoaderOptionSRGB:@NO,MTKTextureLoaderOptionGenerateMipmaps:@YES} error:&e];must(carving!=nil,e.localizedDescription);
 if(last<=first)return 0;
 auto lettering=titleAtlas();
 auto pages=materialPages(@"assets/surfaces.raw",1024,1024,20,MTLPixelFormatRGBA8Unorm,4);
 auto envMaps=materialPages(@"assets/env.raw",2048,1024,3,MTLPixelFormatRGBA16Float,8);
 auto critters=materialPages(@"assets/hide.raw",1024,1024,3,MTLPixelFormatRGBA8Unorm,4);
 NSUInteger payload=[[[NSFileManager defaultManager] attributesOfItemAtPath:@"assets/pbr.raw" error:nil] fileSize];
 auto catalog=materialPages(@"assets/pbr.raw",768,768,payload/(768*768*4),MTLPixelFormatRGBA8Unorm,4);
 auto flareTex=materialPages(@"assets/embers.raw",512,320,320,MTLPixelFormatRG8Unorm,2,true);
 auto cloudTex=materialPages(@"assets/clouds.raw",256,128,96,MTLPixelFormatR8Unorm,1,true);
 buildWorld();
 auto vb=[dev newBufferWithBytes:vs.data() length:vs.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
 auto ib=[dev newBufferWithBytes:is.data() length:is.size()*4 options:MTLResourceStorageModeShared];
 const auto totalIndices=batches[keeperBatch].start;
 vector<Vertex>().swap(vs);vector<U>().swap(is);
 auto hdr=texture(w,h,MTLPixelFormatRGBA16Float,true);
 auto ms=[&](MTLPixelFormat fmt){
    auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:NO];
    d.textureType=MTLTextureType2DMultisample;d.sampleCount=2;d.storageMode=MTLStorageModeMemoryless;d.usage=MTLTextureUsageRenderTarget;
    return [dev newTextureWithDescriptor:d];};
 auto z=ms(MTLPixelFormatDepth32Float);auto scene=ms(MTLPixelFormatRGBA16Float);
 // Second view below the true water plane. Render only solid banks and sky, never the surface itself.
 const int mw=(w+1)/2,mh=(h+1)/2;
 auto mirrorLit=shader(@"solidVS",@"solidPS",false,false,true);
 auto mirrorSky=shader(@"skyVS",@"skyPS",false,false,true);
 auto reflection=texture(mw,mh,MTLPixelFormatRGBA16Float,true);
 auto mirrorZ=texture(mw,mh,MTLPixelFormatDepth32Float);
 MTLRenderPassDescriptor* below=[MTLRenderPassDescriptor renderPassDescriptor];
 below.colorAttachments[0].texture=reflection;below.colorAttachments[0].loadAction=MTLLoadActionDontCare;below.colorAttachments[0].storeAction=MTLStoreActionStore;
 below.depthAttachment.texture=mirrorZ;below.depthAttachment.loadAction=MTLLoadActionClear;below.depthAttachment.clearDepth=0;below.depthAttachment.storeAction=MTLStoreActionDontCare;
 auto result=texture(w,h,MTLPixelFormatRGBA8Unorm,false,true);
 auto exposureSum=texture(w,h,MTLPixelFormatRGBA16Float,false,true);
 MTLDepthStencilDescriptor* depth=[MTLDepthStencilDescriptor new];depth.depthCompareFunction=MTLCompareFunctionGreaterEqual;depth.depthWriteEnabled=YES;
 auto depthState=[dev newDepthStencilStateWithDescriptor:depth];
 depth.depthWriteEnabled=NO;
 auto softDepth=[dev newDepthStencilStateWithDescriptor:depth];
 auto sunMap = texture(3072,3072,MTLPixelFormatDepth32Float,false);
 @autoreleasepool{
   MTLRenderPipelineDescriptor *d=[MTLRenderPipelineDescriptor new];
   d.vertexFunction=[lib newFunctionWithName:@"occluderVS"];
   d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
   auto state=[dev newRenderPipelineStateWithDescriptor:d error:&e];must(state!=nil,e.localizedDescription);
   MTLRenderPassDescriptor *shade=[MTLRenderPassDescriptor renderPassDescriptor];
   shade.depthAttachment.texture=sunMap;shade.depthAttachment.loadAction=MTLLoadActionClear;shade.depthAttachment.clearDepth=0;shade.depthAttachment.storeAction=MTLStoreActionStore;
   auto cmd=[queue commandBuffer];
   auto blit=[cmd blitCommandEncoder];[blit generateMipmapsForTexture:lettering];[blit generateMipmapsForTexture:pages];[blit generateMipmapsForTexture:envMaps];[blit generateMipmapsForTexture:critters];[blit generateMipmapsForTexture:catalog];[blit endEncoding];
   auto enc=[cmd renderCommandEncoderWithDescriptor:shade];
   [enc setDepthStencilState:depthState];[enc setRenderPipelineState:state];[enc setVertexBuffer:vb offset:0 atIndex:1];
   [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:totalIndices indexType:MTLIndexTypeUInt32 indexBuffer:ib indexBufferOffset:0];
   [enc endEncoding];[cmd commit];[cmd waitUntilCompleted];must(cmd.status==MTLCommandBufferStatusCompleted,cmd.error.localizedDescription);
 }
 auto silhouette=texture(2048,2048,MTLPixelFormatDepth32Float,false);
 auto sd=[MTLRenderPipelineDescriptor new];sd.vertexFunction=[lib newFunctionWithName:@"localVS"];sd.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 auto localDepth=[dev newRenderPipelineStateWithDescriptor:sd error:&e];must(localDepth!=nil,e.localizedDescription);
 MTLRenderPassDescriptor *local=[MTLRenderPassDescriptor renderPassDescriptor];
 local.depthAttachment.texture=silhouette;local.depthAttachment.loadAction=MTLLoadActionClear;local.depthAttachment.clearDepth=0;local.depthAttachment.storeAction=MTLStoreActionStore;
 MTLRenderPassDescriptor* pass=[MTLRenderPassDescriptor renderPassDescriptor];
 pass.colorAttachments[0].texture=scene;pass.colorAttachments[0].resolveTexture=hdr;pass.colorAttachments[0].loadAction=MTLLoadActionDontCare;pass.colorAttachments[0].storeAction=MTLStoreActionMultisampleResolve;
 pass.depthAttachment.texture=z;pass.depthAttachment.loadAction=MTLLoadActionClear;pass.depthAttachment.clearDepth=0;pass.depthAttachment.storeAction=MTLStoreActionDontCare;
 vector<U> rgba(size_t(w)*h);
 const auto start=chrono::steady_clock::now();int count=0;double gpuTime=0;
 vector<int> order;
 if(argc>6){for(int j=6;j<argc;j++)order.push_back(atoi(argv[j]));}
 else for(int i=first;i<last;i+=step)order.push_back(i);
 for(int i:order)@autoreleasepool{
  float t=(i%1800)/30.f;Push a=makePush(t,w,h);
  // Integrate the lotus aperture movement separately from the camera's ordinary
  // velocity pass. Keep the lens pose fixed to the original master sample.
  int shutter=((i>=1738&&i<=1776)||(i>=25&&i<=51))?9:1;
  if(idAudit)shutter=1;
  a.pr.w=idAudit?-1:shutter;
  for(int sample=0;sample<shutter;sample++)@autoreleasepool{
  a.pf.w=sample;
  a.u.w=t+((sample+.5f)/shutter-.5f)*(.447f/30.f);
  id<MTLCommandBuffer> cmd=[queue commandBuffer];
  if(t>3&&t<55){
   auto lensLights=[cmd renderCommandEncoderWithDescriptor:local];
   [lensLights setDepthStencilState:depthState];[lensLights setRenderPipelineState:localDepth];
   [lensLights setVertexBuffer:vb offset:0 atIndex:1];[lensLights setVertexBytes:&a length:sizeof a atIndex:0];
   V right=unit(cross(Y,a.sun.v)),up=cross(a.sun.v,right);
   U firstIdx=0,lastIdx=0;
   auto closeBatch=[&](){if(lastIdx>firstIdx)[lensLights drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:lastIdx-firstIdx indexType:MTLIndexTypeUInt32 indexBuffer:ib indexBufferOffset:firstIdx*4];};
   for(int j=0;j<keeperBatch;j++){
    auto b=batches[j];
    V delta=b.loc-a.p.v-a.f.v*89.f;
    if(abs(dot(delta,right))>174+b.rad||abs(dot(delta,up))>174+b.rad||abs(dot(delta,a.sun.v))>335+b.rad)continue;
    if(lastIdx!=b.start){closeBatch();firstIdx=b.start;}lastIdx=b.end;
   }
   closeBatch();[lensLights endEncoding];
  }
  const Push direct=a;
  bool reflects=!idAudit&&t>3.80f&&t<30.20f&&a.p.v.y>.03f;
  for(int reverse=reflects?1:0;reverse>=0;--reverse){
   a=direct;
   if(reverse){
     a.p.v.y*=-1;a.f.v.y*=-1;a.u.v.y*=-1;a.r.v.y*=-1;
     a.meta.v.x=mw;a.meta.v.y=mh;a.pf.w=-2;
   }
   auto enc=[cmd renderCommandEncoderWithDescriptor:(reverse?below:pass)];
   [enc setFragmentTexture:((!reverse&&reflects)?reflection:carving) atIndex:10];
  [enc setDepthStencilState:depthState];[enc setVertexBytes:&a length:sizeof a atIndex:0];[enc setFragmentBytes:&a length:sizeof a atIndex:0];
  [enc setFragmentTexture:pages atIndex:4];[enc setFragmentTexture:envMaps atIndex:5];[enc setFragmentTexture:critters atIndex:6];[enc setFragmentTexture:flareTex atIndex:7];[enc setFragmentTexture:cloudTex atIndex:8];[enc setFragmentTexture:catalog atIndex:9];
  [enc setRenderPipelineState:(reverse?mirrorSky:sky)];[enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [enc setRenderPipelineState:(reverse?mirrorLit:solid)];[enc setVertexBuffer:vb offset:0 atIndex:1];[enc setFragmentTexture:carving atIndex:0];[enc setFragmentTexture:sunMap atIndex:1];[enc setFragmentTexture:silhouette atIndex:2];
  [enc setVertexTexture:lettering atIndex:0];[enc setFragmentTexture:lettering atIndex:3];
  U begin=0,end=0;
  auto flush=[&](){if(end>begin)[enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:end-begin indexType:MTLIndexTypeUInt32 indexBuffer:ib indexBufferOffset:begin*4];};
  vector<const Batch*> water;
  for(auto& batch:batches){
   if(&batch==&batches[keeperBatch] && t>2.84&&t<56.1)break;
   if(&batch==&batches[arcBatch] && t>4.38 && t<52.12)continue;
   V delta=batch.loc-a.p.v;float dist=dot(delta,a.f.v),rg=batch.rad;
   if(dist < -rg||abs(dot(delta,a.r.v))>dist*a.p.w+rg*1.62f||abs(dot(delta,a.u.v))>dist*a.p.w/a.r.w+rg*1.23f)continue;
   if(dist>batch.limit+rg+30000*ss(.0,.101,a.meta.v.z))continue;
   if(dist>1650+rg+30000*ss(.0,.101,a.meta.v.z) && a.p.v.y<240)continue;
   if((&batch>=batches.data()+firstJet && &batch<batches.data()+afterJet)||(&batch>=batches.data()+firstAtmos && &batch<batches.data()+lastAtmos)){water.push_back(&batch);continue;}
   if(batch.start!=end){flush();begin=batch.start;}end=batch.end;
  }
  flush();
  if(!reverse&&!idAudit&&!water.empty()){
   // Composite each narrow jet back-to-front, after solid geometry has written depth.
   stable_sort(water.begin(),water.end(),[&](auto left,auto right){return dot(left->loc-right->loc,a.f.v)>0;});
   [enc setDepthStencilState:softDepth];
   for(auto b:water){
      bool v=b>=batches.data()+firstAtmos && b<batches.data()+lastAtmos;
      [enc setRenderPipelineState:(v?atmosphere:cascade)];
      [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:b->end-b->start indexType:MTLIndexTypeUInt32 indexBuffer:ib indexBufferOffset:b->start*4];
   }
  }
  if(!reverse&&!idAudit&&(t>58.09||t<1.48)){
     [enc setDepthStencilState:softDepth];[enc setRenderPipelineState:filaments];
     [enc setVertexTexture:lettering atIndex:0];
     [enc drawPrimitives:MTLPrimitiveTypePoint vertexStart:0 vertexCount:8280];
  }
  [enc endEncoding];auto blit=[cmd blitCommandEncoder];[blit generateMipmapsForTexture:(reverse?reflection:hdr)];[blit endEncoding];
  }
  a.u.w=t;
  auto pe=[cmd computeCommandEncoder];[pe setTexture:exposureSum atIndex:4];[pe setComputePipelineState:print];[pe setBytes:&a length:sizeof a atIndex:0];[pe setTexture:hdr atIndex:0];[pe setTexture:result atIndex:1];[pe setTexture:lettering atIndex:2];[pe setTexture:silhouette atIndex:3];
  [pe dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[pe endEncoding];[cmd commit];[cmd waitUntilCompleted];must(cmd.status==MTLCommandBufferStatusCompleted,cmd.error.localizedDescription);
  gpuTime+=cmd.GPUEndTime-cmd.GPUStartTime;
  }
  [result getBytes:rgba.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
  if(fwrite(rgba.data(),4,w*h,stdout)!=w*h)return 5;
  count++;
  if(count%240==0||count==order.size())fprintf(stderr,"%d frames, %.2fs wall, %.2fs GPU\n",count,chrono::duration<double>(chrono::steady_clock::now()-start).count(),gpuTime);
  if(step==1)usleep(4400);
 }
 }
 return 0;
}
