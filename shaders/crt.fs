uniform sampler2D texture;
uniform float iTime;
uniform vec2 iResolution;
uniform bool doCurve;
vec2 curve(vec2 uv, float str)
{
	uv = (uv - 0.5) * 2.0;
	uv *= str;
	uv.x *= 1.0 + pow((abs(uv.y) / 5.0), 2.0);
	uv.y *= 1.0 + pow((abs(uv.x) / 4.0), 2.0);
	uv  = (uv / 2.0) + 0.5;
	uv =  uv *0.92 + 0.04;
	return uv;
}
vec2 CRTCurveUV( vec2 uv, float str )
{
    uv = uv * 2.0 - 1.0;
    vec2 offset = ( str * abs( uv.yx ) ) / vec2( 6.0, 4.0 );
    uv = uv + uv * offset * offset;
    uv = uv * 0.5 + 0.5;
    return uv;
}
void main()
{
    vec2 q = gl_TexCoord[0].xy;
    vec2 uv = gl_TexCoord[0].xy;
   if(doCurve) uv = curve( uv, 2.0);
   // CRTCurveUV( uv, 1.5);
  
    vec4 col;
	float x =  sin(0.3*iTime+uv.y*21.0)*sin(0.7*iTime+uv.y*29.0)*sin(0.3+0.33*iTime+uv.y*31.0)*0.0017;

    col.r = texture2D(texture,vec2(x+uv.x+0.001,uv.y+0.001)).x+0.05;
    col.g = texture2D(texture,vec2(x+uv.x+0.000,uv.y-0.002)).y+0.05;
    col.b = texture2D(texture,vec2(x+uv.x-0.002,uv.y+0.000)).z+0.05;
    col.a = texture2D(texture,vec2(x+uv.x-0.002,uv.y+0.000)).a+0.05;
    col.r += 0.08*texture2D(texture,0.75*vec2(x+0.025, -0.027)+vec2(uv.x+0.001,uv.y+0.001)).x;
    col.g += 0.05*texture2D(texture,0.75*vec2(x+-0.022, -0.02)+vec2(uv.x+0.000,uv.y-0.002)).y;
    col.b += 0.08*texture2D(texture,0.75*vec2(x+-0.02, -0.018)+vec2(uv.x-0.002,uv.y+0.000)).z;
    col.a += 0.08*texture2D(texture,0.75*vec2(x+-0.02, -0.018)+vec2(uv.x-0.002,uv.y+0.000)).a;

    col = clamp(col*0.6+0.4*col*col*1.0,0.0,1.0);

    float vig = (0.0 + 1.0*16.0*uv.x*uv.y*(1.0-uv.x)*(1.0-uv.y));
	col *= vec4(vec3(pow(vig,0.3)),1.0);

    col *= vec4(0.95,1.05,0.95,1.0);
	col *= 2.8;

	float scans = clamp( 0.35+0.35*sin(3.5*iTime+uv.y*iResolution.y*1.5), 0.0, 1.0);
	
	float s = pow(scans,1.7);
	col = col*vec4(vec3( 0.4+0.7*s),1.0) ;

    col *= 1.0+0.01*sin(110.0*iTime);
	if (uv.x < 0.0 || uv.x > 1.0)
		col *= 0.0;
	if (uv.y < 0.0 || uv.y > 1.0)
		col *= 0.0;
	 //uv = CRTCurveUV( uv, 3.0 );
	col*=1.0-0.65*vec4(vec3(clamp((mod(gl_TexCoord[0].x, 2.0)-1.0)*2.0,0.0,1.0)),1.0);
	

    gl_FragColor = vec4(col.rgb,texture2D(texture,uv).w);
	//FragColor = gl_Color;
}