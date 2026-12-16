#include <metal_stdlib>
using namespace metal;
struct Vertex {packed_float3 p, color; uint finish;};
struct Scene {float4 camera;float4 data;float4 view;};
struct Out {float4 position [[position]];float3 color;float3 world;float depth; uint finish [[flat]];};
vertex Out foundry(uint i [[vertex_id]],device const Vertex *points [[buffer(0)]],constant Scene& s [[buffer(1)]]){
    float3 pos=points[i].p, delta=pos-s.camera.xyz;
    float2 f=float2(sin(s.camera.w),cos(s.camera.w));
    float z=dot(delta.xy,f),x=dot(delta.xy,float2(f.y,-f.x));
    float height=delta.z*cos(s.view.x)-z*sin(s.view.x);
    z=z*cos(s.view.x)+delta.z*sin(s.view.x);
    float4 clip=float4(x*1.72/s.data.x,height*1.72+.095*z,z*1.001-.045,z);
    return {clip,float3(points[i].color),pos,z,points[i].finish};
}
float hash(float2 xy){
    float3 p=fract(float3(xy.xyx)*.1031);
    p+=dot(p,p.yzx+33.33);
    return fract((p.x+p.y)*p.z);
}
fragment float4 ink(Out v [[stage_in]],constant Scene& s [[buffer(1)]]){
    float3 p=v.world;
    float3 col=v.color;
    float2 uv=v.position.xy/s.data.zw;
    float2 ndc=uv*2.-1.;
    float2 q=abs(p.xy);
    float edge=max(q.x,q.y);
    float3 fire=float3(1.,.28,.045);
    float3 normal=normalize(cross(dfdx(p),dfdy(p)));
    float3 light=normalize(float3(-.6,.24,.8));
    float sun=saturate(dot(normal,light));
    float grain=hash(floor((p.xy+p.zz)*80.))-.5;
    float seams=abs(min(q.x,q.y)-2.7);
    float3 radiance=fire*(.18+.8/(1.+seams*seams)) * smoothstep(7.,12.,edge);
    float emissive=smoothstep(.72,.94,max(col.r,col.g));
    float3 shaded=col*(float3(.65,.66,.77)+.48*sun+radiance*2.4+grain*.14);
    if(v.finish==128){
        float seam=smoothstep(.47,.49,abs(fract(p.y*1.4)-.5));
        shaded=col*(1.08+grain*.14-.44*seam)+float3(.055,.061,.076);
    }else if(v.finish==255 && p.z<.021){
        float r=hash(floor(p.xy*float2(9.,65.)));
        shaded+=fire*(.07+.45/(1.+seams*seams*4.))*(.2+.8*r)*smoothstep(2.,11.,edge);
        shaded*=.84+.3*r;
    }
    col=mix(shaded,col,emissive);
    col+=.24*radiance+fire*.06*exp(-abs(p.z-.1)*2.);
    float haze=saturate((v.depth-3.)/27.);
    col=mix(col,float3(.69,.24,.115),haze*.57);
    if(v.finish==48 || v.finish==64) col=v.color;
    if(v.finish==192) col=v.color*1.25;
    col*=1.-.32*dot(ndc,ndc);
    return float4(col,1);
}
vertex float4 sky(uint i [[vertex_id]]){
    return float4(i==1?3.:-1.,i==2?3.:-1.,.99999,1.);
}
fragment float4 dusk(float4 p [[position]],constant Scene& s [[buffer(1)]]){
    float2 uv=p.xy/s.data.zw;
    float3 c=mix(float3(.39,.085,.075),float3(1.,.58,.22),smoothstep(.0,.32,uv.y));
    return float4(c+float3(hash(p.xy)*.032),1.);
}
