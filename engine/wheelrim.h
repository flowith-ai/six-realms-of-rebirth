#pragma once
// The moulding is part of the fixed bronze seat of the iris.
// Only the decoration of its upper arc differs between the two cuts.
bool inscribedCut=false;
void buildSeat(){
  constexpr U seat=0x2c000000,lip=0x2d000000,edge=0x2e000000,bud=0x2f000000,seed=0x30000000, inscription=0x31000000;
  const float r1=.4275f,r2=.596f;
  auto centre=altar(0,0,0);
  auto at=[=](float a,float r,float d){return altar(sinf(a)*r,cosf(a)*r,d);};
  auto recess=[](float t){return .135f+.007f*sinf(3.14159f*t)-.006f*sinf(6.28318f*t);};
  for(int section=0;section<2;section++){
     float begin=section?.661f:-.661f;
     float end=section?TAU-.661f:.661f;
     bool text=inscribedCut&&!section;
     grid(text?682:280,text?184:16,text?inscription:seat,[&](float u,float v){
        return at(mixv(begin,end,u),mixv(r1,r2,v),recess(v));});
  }
  // Recesses, narrow wires, bead moulding, open throat.
  for(float r:{r1,r2})grid(329,3,edge,[&](float u,float v){return at(u*TAU,r,.135f-.154f*v);});
  for(float r:{.427f,.444f,.4525f,.575f,.584f,.596f}){
    float v=(r-r1)/(r2-r1);
    ring(centre-DN*(SR*recess(v)),X,UP,SR*r,SR*((r==.427f||r==.596f)?.0062f:.00246f),r==.4525f||r==.575f?edge:lip,348,8);
  }
  for(int j=0;j<144;j++){
    float a=TAU*j/144,rad=.586f;
    V u=X*sinf(a)+UP*cosf(a),v=X*cosf(a)-UP*sinf(a);
    bead(at(a,rad,.14),u*14,v*10,DN*14,j%6?edge:seed,8);
  }
  // 24 mandorla-shaped incisions, four narrow petals either side of each vein.
  for(int j=0;j<24;j++){
    float a=(j+.5f)*TAU/24;
    if(inscribedCut&&min(j,23-j)<2)continue;
    V u=X*sinf(a)+UP*cosf(a),v=X*cosf(a)-UP*sinf(a);
    auto centrePetal=[=](float t,float s){
       float width=.048f*powf(max(0.f,sinf(t*3.14159f)),.82f);
       float r=.456+.116*t;
       float z=recess((r-r1)/(r2-r1))+.001f+.012f*sinf(3.14159*t)*(1.-.74*s*s);
       return at(a+width*s,r,z);
    };
    grid(18,16,bud,[&](float x,float y){return centrePetal(y,x*2-1);});
    for(float d:{-1.f,1.f}){
      for(int i=0;i<12;i++)beam(centrePetal(i/12.f,d),centrePetal((i+1)/12.f,d),4.13,lip);
      grid(12,16,edge,[&](float x,float y){
         float r=.466+.089*y;
         float s=(x*2-1),q=(.075f+.03f*y*y-.034f*(1.-y)+.027f*s*sinf(3.14159*y));
         float z=recess((r-r1)/(r2-r1))+.0013+.009*sinf(3.14159*y)*(1.-s*s);
         return at(a+d*q,r,z);
      });
    }
    for(int i=0;i<9;i++)beam(centrePetal(i/9.f,0),centrePetal((i+1)/9.f,0),4.3,edge);
    bead(centrePetal(.51f,0),u*29,v*17,DN*14,seed,10);
  }
  for(int j=0;j<24;j++){
    float a=j*TAU/24;
    if(inscribedCut&&min(j,24-j)<3)continue;
    V u=X*sinf(a)+UP*cosf(a),v=X*cosf(a)-UP*sinf(a);
    V marker=at(a,.516,.154);
    ring(marker,u,v,52,6.82,lip,20,6);
    bead(marker,u*24,v*24,DN*24,seed,9);
  }
}
