// A long swell for silhouettes, then a wind spectrum with analytic derivatives.
// The two functions share phase and dispersive speed. Short waves fade over a pixel footprint.
float swell(float2 p,float t,float sea) {
  float h=.14*sin(dot(p,float2(.184,.083))+1.41*t);
  h+=.09*sin(dot(p,float2(-.109,.32))-1.82*t+.34);
  h+=.044*cos(dot(p,float2(-.37,.252))-2.081*t);
  h+=.051*sin(dot(p,float2(.204,.46))-2.18*t);
  return h*sea;
}
float2 capillary(float2 p,float t,float sea,float px) {
 float2 grad=float2(0.);
 float2 dir=normalize(float2(.84,.55));
 float k=.571;
 for(int j=0;j<11;j++){
  float f=float(j);
  float2 axis=dir*k;
  float phase=dot(p,axis)-sqrt(9.81*k)*t+f*f;
  float g=cos(phase)+.19*cos(2.*phase);
  grad+=dir*g*(.035+.0021*f)*(1.-smoothstep(.65,2.82,px*k));
  dir=float2(.541*dir.x-.841*dir.y,.841*dir.x+.541*dir.y);
  k*=1.53;
 }
 float2 sw=.14*float2(.184,.083)*cos(dot(p,float2(.184,.083))+1.41*t);
 sw+=.09*float2(-.109,.32)*cos(dot(p,float2(-.109,.32))-1.82*t+.34);
 sw-=.044*float2(-.37,.252)*sin(dot(p,float2(-.37,.252))-2.081*t);
 sw+=.051*float2(.204,.46)*cos(dot(p,float2(.204,.46))-2.18*t);
 float2 gust=p*.099+float2(.082,-.038)*t;
 float gusts=.49+.78*fb(gust);
 return (sw+grad*gusts)*sea;
}
