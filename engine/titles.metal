// Text is evaluated after camera integration but in the scene's linear light.
// Coordinates for the cartouches are in a 2048-wide reference print.
float gauss(float x){return exp(-x*x);}
float4 timeWindow(int j){
 switch(j){
  case 0:return float4(4.06,4.99,6.88,7.72);
  case 1:return float4(12.42,13.55,16.47,17.61);
  case 2:return float4(21.24,22.34,25.51,26.72);
  case 3:return float4(30.62,31.61,34.05,35.21);
  case 4:return float4(37.67,38.78,41.49,42.64);
  case 5:return float4(45.15,46.32,49.94,51.12);
  default:return float4(54.63,55.54,56.83,57.57);
 }
}
float maskAt(texture2d<float> atlas,float2 p,float lod){
 return atlas.sample(sam,p/float2(4096.,2048.),level(lod)).r;
}
float3 englishCaption(float3 c,float2 uv,constant Push&a,texture2d<float> atlas,int idx,float4 timing){
 float t=a.u.w;
 float f=(t-timing.x)/(timing.w-timing.x);
 // Set the closing title in the open sky, clear of the rising rim.
 float2 q=uv*float2(2048.,858.)-float2(112.,idx==6?165.:410.);
 q.y+=8.*(f-.5);
 if(q.x>1250.||abs(q.y)>640.)return c;
 float width=atlas.read(uint2(idx+1,0),0).r*510.;
 float open=smoothstep(timing.x,timing.y,t)*(1.-smoothstep(timing.z,timing.w,t));
 // A soft falloff follows the measured ink span. Roll off the bright flames
 // and lanterns behind the letters without lowering the rest of the scene.
 float dx=max(0.,abs(q.x-.5*width)-.37*width);
 float field=gauss((q.x-.5*width)/(196.+.48*width))*gauss(q.y/243.);
 float lit=dot(c,float3(.23,.71,.06));
 c*=1.-open*field*mix(.14,.415,smoothstep(.03,.39,lit));
 float gate=gauss(dx/156.)*gauss(q.y/116.);
 float peak=max(0.,dot(c,float3(.23,.71,.06))-.17);
 c/=1.+open*gate*5.18*peak*peak/(.212+peak);
 if(q.x< -21.||q.x>width+21.||abs(q.y)>66.)return c;
 bool verse=q.y>0.;
 float phase=saturate(q.x/width);
 float d=t-.216*(phase-.5)-(verse?.15:0.);
 float enter=smoothstep(timing.x+.13,timing.y-.14,d);
 float leave=smoothstep(timing.z+.04,timing.w-.27,d);
 float opacity=enter*(1.-leave);
 float2 p=float2(1360.*(idx%3)+96.,384.*(idx/3)+192.)+q*2.5;
 float lod=log2(5120./a.meta.x);
 float core=maskAt(atlas,p,lod);
 float near=maskAt(atlas,p,lod+1.46);
 float far=maskAt(atlas,p,lod+3.08);
 float dapple=fb(q*.17+float2(10.24,0.));
 float glint=gauss((phase+.49-2.24*enter)*4.);
 float3 color=verse?float3(1.72,1.095,.475):float3(2.34,2.11,1.57);
 color*=.88+.25*dapple+.72*glint;
 c*=1.-.89*min(1.,near*2.2+far*.5)*opacity;
 c+=color*(.099*near+.148*far)*opacity;
 c=mix(c,color,opacity*saturate(core*1.14));
 if(idx!=6){
   float hair=exp(-abs(q.y)*1.36)*smoothstep(5.,14.,q.x)*(1.-smoothstep(72.,168.,q.x));
   float tip=1.-smoothstep(1.4,3.1,abs(q.x-2.)*.62+abs(q.y));
   c+=float3(.88,.53,.186)*(.56*hair+tip)*open;
 }
 return c;
}
float3 captions(float3 c,float2 uv,constant Push&a,texture2d<float> atlas){
 float t=a.u.w;
 int idx=t<10.?0:t<20.?1:t<30.?2:t<37.?3:t<44.?4:t<53.?5:6;
 float4 timing=timeWindow(idx);
 if(t<=timing.x||t>=timing.w)return c;
 if(atlas.read(uint2(0,0),0).r>.5)return englishCaption(c,uv,a,atlas,idx,timing);
 float f=(t-timing.x)/(timing.w-timing.x);
 float2 origin=float2(210.,410.);
 if(idx==6)origin=float2(172.,421.);
 float2 q=(uv-.5)*float2(2048.,858.)+float2(1024.,429.)-origin;
 q.y+=8.*(f-.5);
 if(abs(q.x)>376.)return c;
 float field=gauss(q.x/221.)*gauss(q.y/342.);
 float open=smoothstep(timing.x,timing.y,t)*(1.-smoothstep(timing.z,timing.w,t));
 float lit=dot(c,float3(.23,.71,.06));
 c*=1.-open*field*mix(.27,.706,smoothstep(.021,.317,lit));
 // Keep highlights rolling off behind the two columns even when a flame passes
 // very close to the lens. Use the same smooth knee for fire, lanterns and foam.
 float gate=gauss((q.x+7.)/112.)*gauss(q.y/203.);
 float energy=dot(c,float3(.23,.71,.06));
 float peak=max(0.,energy-.087);
 float deflect=peak*peak/(.126+peak);
 c/=1.+deflect*open*gate*5.48;
 if(abs(q.x)>95.||abs(q.y)>191.)return c;
 bool small=q.x< -14. && idx!=6;
 float phase=(q.y+185.)/373.;
 float d=t-.236*(phase-.5)-(small?.18:0.);
 float enter=smoothstep(timing.x+.15,timing.y-.12,d);
 float leave=smoothstep(timing.z+.06,timing.w-.25,d);
 float opacity=enter*(1.-leave);
 float2 p=3.*(q+float2(192.*idx+96.,192.));
 float lod=log2(6144./a.meta.x);
 float core=maskAt(atlas,p,lod);
 float near=maskAt(atlas,p,lod+1.65);
 float far=maskAt(atlas,p,lod+3.61);
 float dapple=fb(q*.17+float2(10.24,0.));
 float glint=gauss((phase+.49-2.24*enter)*4.);
 float3 color=small?float3(1.39,.898,.409):float3(2.34,2.11,1.57);
 color*=.88+.25*dapple+.72*glint;
 c*=1.-.89*min(1.,near*2.2+far*.5)*opacity;
 c+=color*(.106*near+.19*far)*opacity;
 c=mix(c,color,opacity*saturate(core*1.12));
 if(idx!=6){
   float ink=exp(-abs(q.x+13.)*1.42)*smoothstep(0.,52.,127.-abs(q.y));
   float2 q0=float2(q.x+13.,abs(q.y)-128.);
   float tip=1.-smoothstep(1.3,2.9,abs(q0.x)+abs(q0.y)*.58);
   c+=float3(.88,.53,.186)*(.48*ink+tip)*opacity;
 }
 return c;
}
// Project the analytic aperture onto its actual 3D plane. Each domain's last o is the brass eye,
// expanding with both rows of petal tips, even as the camera changes distance and yaw.
float3 signature(float3 c,float3 ray,constant Push&a,texture2d<float> atlas){
 float k=a.u.w-60.*step(30.,a.u.w);
 if(abs(k)>2.07)return c;
 bool english=atlas.read(uint2(0,0),0).r>.5;
 float3 axis=normalize(float3(0.,-.48,.87727)),up=float3(0.,axis.z,-axis.y);
 float3 origin=float3(0.,70.,-170.)-axis*4230.;
 float hinge=(1.-closure(k))*1.558;
 float offset=.094-.342*sin(hinge)-.012*cos(hinge);
 float radius=.405-.342*cos(hinge)+.012*sin(hinge);
 float z=dot(origin-a.p.xyz,axis)-offset*3100.;
 float3 v=a.p.xyz+ray*(z/max(.1,dot(ray,axis)))-origin;
 float2 q=float2(v.x,-dot(v,up))*(19.5/(3100.*.063));
 float r=length(q);
 float R=19.5*radius/.069;
 float delta=r-R;
 float progress=smoothstep(-1.82,-1.09,k)*(1.-smoothstep(.86,1.63,k));
 float stage=smoothstep(-1.62,-.94,k)*(1.-smoothstep(.6,1.073,k));
 float halo=gauss(delta/9.);
 float clock=atan2(q.y,q.x);
 float jump=gauss((k+.764)*8.);
 float advance=gauss((k-1.165)*5.2);
 float3 light=float3(1.,.61,.217);
 float2 pad=(q-float2(english?-148.:-19.,-7.))/float2(227.,83.);
 float flank=english?1.-smoothstep(12.,59.,q.x):1.;
 float scrim=exp(-dot(pad,pad))*flank;
 c*=1.-stage*saturate(scrim*1.075)*.55;
 c*=1.-smoothstep(-1.32,-.957,k)*(1.-smoothstep(.788,1.14,k))*(1.-smoothstep(13.,38.,r))*.92;
 if(q.x>-473.&&q.x<(english?6.:224.)&&abs(q.y)<92.){
  float x=saturate(english?-q.x/376.:abs(q.x)/216.);
  float t=k-.226*x;
  float mixIn=smoothstep(-1.42,-.91,t);
  float mixOut=smoothstep(.62,1.028,k+.175*x);
  float power=mixIn*(1.-mixOut);
  float2 inkXY=q;
  float2 dustUV=q*float2(.064,.15);
  float dust=fb(dustUV+float2(-k,.281));
  float dissolve=1.-smoothstep(.0,.85,power);
  inkXY+=float2(-1.,.4)*dissolve*9.*(dust-.53);
  float2 p=(inkXY+float2(480.,100.))*4.+float2(0.,1152.);
  float lod=log2(8192./a.meta.x);
  float mask=maskAt(atlas,p,lod);
  float stain=maskAt(atlas,p,lod+1.5);
  float gleam=maskAt(atlas,p,lod+3.);
  float heat=gauss((k+1.157-.45*x)*7.)+.75*gauss((k-.81+.195*x)*9.);
  float3 alloy=mix(float3(1.55,.826,.241),float3(3.53,2.494,1.23),saturate(.5+dust*.24+heat));
  c*=1.-min(1.,stain*1.53+gleam*.58)*power*.794;
  c+=light*(.29*stain+.55*gleam)*power*(.45+heat);
  float bevel=maskAt(atlas,p+float2(-2.5,-2.5),lod+.55)-maskAt(atlas,p+float2(2.5,2.5),lod+.55);
  float gold=.593+.557*dust+.61*heat-.304*bevel;
  c=mix(c,alloy*gold,power*saturate(mask*1.115));
 }
 float radial=smoothstep(-1.664,-1.143,k)*(1.-smoothstep(1.06,1.61,k));
 float ringWidth=mix(1.53,3.21,cos(clock)*cos(clock));
 float edge=1.-smoothstep(ringWidth-.596,ringWidth+.604,abs(delta+1.12));
 float white=pow(saturate(.5+.5*cos(clock+2.8*k+.91)),7.);
 c+=light*halo*radial*(.227+.31*white+.24*jump+.67*advance);
 c=mix(c,float3(3.,1.98,.881)*(1.+.49*white+.47*jump),radial*edge);
 return c;
}

// The shaft volume follows the altar, not the screen. Two banks of narrow overhead
// openings are integrated only as far as the foreground depth of each pixel.
float3 sanctuary(float3 ray,float z,float noise,constant Push &a){
 float3 axis=normalize(float3(0.,-.48,.87727)),up=float3(0.,axis.z,-axis.y);
 float3 origin=float3(0.,70.,-170.)-axis*4230.;
 float3 v=(a.p.xyz-origin)/3100.;
 float3 eye=float3(v.x,dot(v,up),-dot(v,axis));
 float3 dir=float3(ray.x,dot(ray,up),-dot(ray,axis));
 float tau=a.u.w-60.*step(30.,a.u.w);
 float near=max(0.,(eye.z-2.25)/max(.013,-dir.z));
 float far=min(z/3100.,(eye.z+.25)/max(.013,-dir.z));
 if(far<=near)return 0.;
 float2 accum=0.;
 float ds=(far-near)/19.;
 for(int j=0;j<19;j++){
   float3 p=eye+dir*(near+ds*(.25+.55*noise+float(j)));
   float u=p.x-.613*p.y+.218*p.z;
   float w=p.x+.356*p.y-.304*p.z;
   float n=n2(float2(u*21.,p.z*.41+.063*tau));
   float gate=gauss((u+.476)*3.85)*(.076+.72*n*n)+.12*gauss((u+.185)*25.)+.23*gauss((u+1.52)*6.);
   float blue=gauss((w-1.275)*3.5)*(.12+.42*n2(float2(w*27.,p.z*.22-.041*tau)));
   float mist=n3(p*float3(2.32,2.94,3.96)+float3(.084*tau,0.,0.));
   float plane=gauss((p.z-.59)*1.64);
   accum+=float2(gate,blue)*plane*(.437+1.23*mist)*smoothstep(-.94,2.18,p.y);
 }
 return ds*(float3(.56,.407,.209)*accum.x+float3(.142,.211,.284)*accum.y);
}
float3 devotionalLight(float3 col,float2 uv,float3 ray,float z,float noise,constant Push &a,depth2d<float> aisle){
 float at=a.u.w;
 float hour=at-60.*step(30.,at);
 float temple=1.-smoothstep(1.32,2.47,abs(hour));
 float zenith=smoothstep(3.45,4.16,at)*(1.-smoothstep(9.48,11.5,at));
 float war=smoothstep(9.26,12.11,at)*(1.-smoothstep(18.37,21.,at));
 float city=smoothstep(18.85,22.78,at)*(1.-smoothstep(28.7,30.26,at));
 float fire=smoothstep(36.86,38.72,at)*(1.-smoothstep(51.66,53.94,at));
 float cold=smoothstep(42.,46.47,at)*(1.-smoothstep(50.91,53.36,at));
 float wet=a.f.w;
 float3 sun=a.sun.xyz;
 float3 dir=normalize(ray);
 float3 c=col;
 // A short ray integral through the light-space occlusion map. The existing depth
 // test is reversed: near objects write the largest depths.
 if(at>3.52&&at<53.92&&wet<.998){
   float3 L=localSpace(a.p.xyz,a);
   float reach=min(z,234.);
   float3 T=localSpace(a.p.xyz+ray*reach,a)-L;
   constexpr sampler pcf(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::greater_equal);
   float lit=0.,shade=0.;
   for(int j=0;j<19;j++){
     float h=(float(j)+.22+.56*noise)/19.;
     float3 v=L+T*h;
     float fall=1.-smoothstep(.67,.978,max(abs(v.x),max(abs(v.y),abs(v.z))));
     float visible=aisle.sample_compare(pcf,v.xy*float2(.5,-.5)+.5,.5+v.z*.5+.00091);
     lit+=fall*visible;shade+=fall*(1.-visible);
   }
   float towards=pow(saturate(dot(sun,dir)),9.);
   float oblique=pow(1.-saturate(abs(dir.y+.007)),3.);
   float coverage=reach/3610.*(1.-wet)*smoothstep(3.52,4.1,at)*(1.-smoothstep(52.2,53.9,at));
   float3 hazeColor=mix(float3(.286,.358,.464),float3(1.28,.864,.42),towards);
   hazeColor=mix(hazeColor,float3(.43,.51,.616),city);
   hazeColor=mix(hazeColor,float3(.61,.268,.103),fire);
   float occlusion=shade*coverage;
   c*=exp(-occlusion*(.135+.113*zenith+.014*fire));
   c+=lit*coverage*hazeColor*(.026+.119*towards+.009*oblique)*(.83-.39*city-.34*fire);
 }
 if(temple>0.){
   float3 air=sanctuary(ray,z,noise,a);
   c+=2.27*air*temple;
   float2 loc=float2(uv.x-.55,uv.y-.12);
   float cool=gauss((loc.x-.16)*7.)*gauss(loc.y*2.38);
   c+=float3(.009,.017,.021)*temple*(.42+1.34*cool);
   float3 amber=float3(1.,.504,.165);
   c+=temple*amber*.095*gauss((uv.y-.965)*8.)*smoothstep(.12,.426,abs(uv.x-.5))*(.27+.73*n2(float2(uv.x*32.,uv.y*3.1+hour*.3)));
 }
 float sunAngle=length(dir-sun);
 float daylight=(.65*zenith+war);
 if(daylight>0.){
   float3 q=dir*max(42.,min(460.,z));
   float shafts=fb(float2(6.37*(dir.x-.72*dir.y)+3.26*dir.z,dir.y*.64+at*.031));
   float glint=pow(saturate(shafts),3.5)*gauss(sunAngle*1.68);
   c+=smoothstep(29.,361.,z)*glint*daylight*float3(.255,.198,.113);
 }
 // Separate the bronze underlight from a cooler sky. Reduce the red veil
 // around the two figures in the last chamber without dimming the fire.
 float l=dot(c,float3(.235,.684,.081));
 if(fire>.0){
   float smoke=fire*(1.-smoothstep(.109,.56,l));
   c*=mix(float3(1.),float3(.759,.873,.987),smoke);
   c+=float3(.015,.025,.034)*smoke*(.21+.78*cold)*smoothstep(.52,.86,1.-uv.y);
   c+=float3(.15,.077,.027)*fire*max(0.,l-.234);
 }
 float g=dot(c,float3(.233,.683,.084));
 float balance=smoothstep(.055,.594,g);
 float3 deep=float3(.837,.981,1.136);
 float3 warm=float3(1.142,1.032,.827);
 float3 tint=mix(deep,warm,balance);
 tint=mix(tint,float3(.787,.931,1.064),wet*.7);
 tint=mix(tint,float3(.961,.958,.942),fire*.62);
 c*=tint;
 float silver=.14*temple+.13*zenith+.126*war+.098*wet+.12*fire;
 c=mix(c,float3(dot(c,float3(.232,.689,.079))),silver);
 float key=1.-(zenith*.061+war*.077+fire*.006+temple*.033);
 c*=key*(.963+.186*smoothstep(.037,.37,g));
 c+=float3(.008,.013,.015)*(1.-smoothstep(.047,.17,g))*(.23*war+.38*city+.15*fire+.28*wet+.89*cold);
 float top=gauss((uv.y-.342)*3.39);
 c+=zenith*float3(.012,.022,.031)*(.27+.71*top)*(1.-smoothstep(.051,.43,g));
 return c;
}

// Fine metallic grains pick up light from the wheel. Each originates on the actual
// system glyph contours, converges there at the toll and rejoins the turning hub.
struct Fleck{float4 p[[position]];float size[[point_size]];float3 color;float weight;};
vertex Fleck goldVS(constant Push&a[[buffer(0)]],texture2d<float> atlas[[texture(0)]],uint i[[vertex_id]]){
 float k=a.u.w-60.*step(30.,a.u.w);
 float2 key=float2(float(i%151),float(i/151));
 float4 rnd=float4(hash(key+21.8),hash(key.yx+.621),hash(key+float2(.139,21.3)),hash(key*1.51+18.67));
 bool english=atlas.read(uint2(0,0),0).r>.5;
 float2 q=float2(english?-399.+379.*rnd.x:-256.+456.*rnd.x,-60.+84.*rnd.y);
 float2 ink=(q+float2(480.,100.))*4.+float2(0.,1152.);
 float density=maskAt(atlas,ink,1.89);
 Fleck o={float4(-3.,-3.,0.,1.),1.,0.,0.};
 if(density<.235)return o;
 float x=saturate(english?-q.x/382.:abs(q.x)/216.);
 float begin=-1.286+.223*x+.216*(rnd.w-.5);
 float finish=.828-.142*x+.207*(rnd.z-.5);
 float arrival=1.-smoothstep(begin-.51,begin+.101,k);
 float departure=smoothstep(finish-.064,finish+.532,k);
 float drift=arrival+departure;
 if(drift<=.00001||drift>.9999)return o;
 float deg=6.2831853*(rnd.w+.18*rnd.z)+.573*k;
 float rad=arrival>0.?47.:24.;
 float2 landing=float2(cos(deg),sin(deg))*rad;
 float wind=(rnd.z-.54)*126.+(arrival>0.?-66.:46.);
 float f=powr(drift,1.326);
 q=mix(q,landing,f)+float2(wind*.111,wind)*(sin(f*3.14159)*(.23+.69*x));
 q+=float2(26.,18.)*float2(sin(deg+f*4.73),cos(deg*2.+f*6.54))*sin(3.14159*f)*rnd.y;
 float3 axis=normalize(float3(0.,-.48,.87727)),up=float3(0.,axis.z,-axis.y);
 float3 origin=float3(0.,70.,-170.)-axis*4230.;
 float3 dust=origin+(float3(q.x,0.,0.)-up*q.y)*(.063*3100./19.5)-axis*(.082*3100.);
 float3 delta=(dust-a.p.xyz)*(.833-.106*drift);
 float z=dot(delta,a.f.xyz);
 o.p=float4(dot(delta,a.r.xyz)/a.p.w,dot(delta,a.u.xyz)*a.r.w/a.p.w,.104,z);
 o.size=max(1.,(1.23+4.19*powr(rnd.z,3.))*a.meta.x/2048.);
 o.color=float3(4.37,2.01,.489)*(1.+1.28*rnd.z);
 o.weight=.46*density*smoothstep(.012,.219,drift)*(1.-smoothstep(.13,.91,drift))*(.41+.58*rnd.w);
 return o;
}
fragment half4 goldPS(Fleck f[[stage_in]],float2 pixel[[point_coord]]){
 float r=length(pixel-.5);
 return half4(half3(f.color),half(f.weight*exp(-r*r*19.4)));
}
