#pragma once
// Drooping beeswax edge, tapered oil flame and lotus-petal brass in the shrine's local basis.
void offering(V foot,float size,float waxHeight,float base,float seed,bool hero){
 V A=X*size,B=UP*size,K=DN*(-size);
 auto edge=[](float a){return X*cosf(a)-DN*sinf(a);};
 V plate=foot+B*base,top=plate+B*waxHeight;
 auto lathe=[&](V origin,vector<pair<float,float>> spec,U c){
   grid(hero?36:18,spec.size()-1,c,[&](float u,float v){
     auto [h,r]=spec[lroundf(v*(spec.size()-1))];return origin+B*h+edge(TAU*u)*(size*r);
   });
 };
 lathe(foot,{{0,.05},{0,1.68},{.22,1.74},{.38,1.48},{.52,1.58},{.82,.88},{1.06,.44},{base-.68f,.38},{base-.56f,.75},{base-.34f,.86},{base,.5}},CAST);
 lathe(plate,{{-.72,.42},{-.39,.94},{-.18,1.44},{.17,1.86},{.26,1.92},{.32,1.75},{.02,1.35},{-.04,.02}},CAST);
 for(float t:{.24f,.42f,.67f}){
   ring(foot+B*(base*t),X,DN,.47f*size,.11f*size,CAST,16,5);
 }
 if(hero)for(int j=0;j<12;j++){
   grid(6,6,CAST,[&](float u,float v){
    float s=(2*u-1),ang=(TAU/12)*(j+s*.52f*powf(max(.003f,sinf(v*TAU*.5f)),.61f));
    return plate+B*(-.57+1.27*v)+edge(ang)*(size*(.83+1.14*v+.19*sinf(v*3.14)+.1*s*s));
   });
 }
 int n=hero?46:22;
 auto lip=[&](float a){return .117f*sinf(4*a+seed)+.07f*cosf(7*a+.61f*seed)+.083f*sinf(3*a-1.6f*seed);};
 U first=vs.size();
 grid(n,13,TAPER,[&](float u,float v){
  float a=u*TAU;
  float drip=powf(.5+.5*sinf(5*a+seed+.82f*sinf(7*a)),14);
  float y=1.-(1.-v)*(1.-v);
  float r=1.0f-.081f*y+.05f*cosf(a*4+seed)+.12f*drip*ss(.45,.91,y);
  return plate+B*(y*(waxHeight+lip(a)))+edge(a)*(r*size);
 });
 for(U i=first;i<vs.size();i++)vs[i].coord={dot((top-vs[i].p)/size,UP),seed,0};
 grid(n,4,TAPER,[&](float u,float v){return top+B*(-.37f+v*(.37f+lip(u*TAU)))+edge(u*TAU)*(size*v*.994);});
 if(hero)for(int j=0;j<9;j++){
   float a=j*2.4+seed;V o=top+edge(a)*(size*.945);
   float h=.21f+(.54f+.5f*sinf(a*3.2f))*waxHeight*.64f;
   V b=o-B*h;trunk(b,o+B*(lip(a)-.15),.112f*size,.157f*size,TAPER,8);
   bead(b,A*.109,B*.23,K*.109,TAPER,10);
 }
 trunk(top-B*.25,top+B*.62,size*.061,size*.049,EBONY,7);
 first=vs.size();
 grid(13,16,WICK,[&](float u,float v){
   float r=.38f*powf(max(.0f,sinf(v*3.14159f)),.54f)*(1.28f-v);
   return top+B*(.26f+2.38f*v)+edge(u*TAU)*(r*size)+A*(.179*v*v);
 });
 for(U i=first;i<vs.size();i++)vs[i].coord={((i-first)/14)/16.f,seed,size};
}
void altarPieces(){
 for(int side:{-1,1}){
   for(int i=0;i<4;i++){
    float d=.13f+.45f*i;
    V p=altar(side*(1.57f+.29f*i),-.22f,d);
    if(i==1) {
      V m=p+UP*4070;
      for(int h=0;h<6;h++)trunk(m+UP*(h*123),m+UP*((h+1)*123),461+43*h,490+71*h,h%3==0?CAST:BASALT,32);
      trunk(m+UP*690,m+UP*11321,727,460,BASALT,34);
      V face=X*(-side*.54f)-DN*.842f,across=X*.842f-DN*(side*.54f);
      piece("pillar0",56,p,face*(1.86f*SR),UP*(2.67f*SR),across*(1.86f*SR));
    }else{
      float r=SR*(i==2?.144f:.096f);
      grid(64,19,BASALT,[&](float u,float v){
         float a=u*TAU;return p+UP*((v-.42f)*5*SR)+(X*cosf(a)+DN*sinf(a))*(r*(.99+.04*cosf(16*a)+.016*cosf(5*a+v*5)));
      });
      for(int j=0;j<16;j++){
        V ax=X*cosf(j*TAU/16.f)+DN*sinf(j*TAU/16.f);
        V b=p+ax*(r*1.033f);
        trunk(b-UP*SR,b+UP*(2.2*SR),7,8,CAST,5);
      }
      for(float v:{-.48f,-.38f,.51f,.58f,1.02f,1.29f,1.34f}){
       V mid=p+UP*(v*SR);
       ring(mid,X,DN,r*1.04f,23,CAST,72,8);
       ring(mid+UP*41,X,DN,r*1.046f,11,CAST,72,6);
       if(v==.51f||v==1.02f)for(int l=0;l<24;l++){
         float a=l*TAU/24;V ax=X*cosf(a)+DN*sinf(a);
         bead(mid+ax*r*1.023f-UP*73,ax*22,UP*63,cross(ax,UP)*27,CAST,8);
       }
      }
    }
    if(i==1)for(float k:{-1.f,1.f}){
     V rim=p+UP*(k*1.16f*SR);
     for(int j=0;j<5;j++)ring(rim+UP*((j-2)*74),X,DN,SR*(.17+.013f*cosf(j*1.7f)),j==2?55:18,CAST,64,6);
    }
   }
   for(int row=0;row<3;row++){
    float z=.32f+row*.58f, y=-.751f+.087f*row;
    V p=altar(side*(1.69f+.046f*row),y,z);
    box(p-UP*544,X*2820,UP*519,DN*484,BASALT);
    for(int k=0;k<3;k++)box(p-UP*(k*122),X*(2856-49*k),UP*21,DN*(447+48*(k%2)),k?BASALT:CAST);
    for(int i=0;i<15;i++){
     V q=p+X*(side*(359.f*(i-7)+39*cosf(7.3f*i-row)))+DN*(77*sinf(i*21.f+side));
     float seed=4.64f*i+row*4.3f+side;
     float w=19+15*powf(.51f+.49f*sinf(seed),2);
     if((i+row)%4==0)piece("wax0",58,q+UP*55,X*111,UP*151,DN*111);
     else offering(q,w,2.6f+1.32f*cosf(seed*2.3f),2.81f+1.61f*sinf(seed),seed,false);
    }
   }
   for(int j=0;j<4;j++){
    V p=altar(side*(.994f+.208f*j),-.562f+.021f*j,1.424f+.013f*(j%2));
    V plinth=altar(side*(.994f+.208f*j),-.571f,1.424f+.013f*(j%2));
    trunk(plinth-UP*66,p-UP*8,162,133,BASALT,28);
    ring(p-UP*9,X,DN,144,12,CAST,30,6);
    trunk(p-UP*18,p,146,144,CAST,32);
    float seed=1.95f*j+side;
    offering(p,69+5*j,3.98f+1.19f*sinf(seed),3.75f+.59f*j+1.12f*cosf(seed),seed,true);
   }
 }
}
