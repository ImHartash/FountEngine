#include "postprocess_common.hlsl"

static const float gStrength = 0.4f; 
static const float gRadius = 0.8f; 
static const float gSoftness = 0.4f;

[numthreads(8, 8, 1)]
void main(uint3 nDispatchThreadID : SV_DispatchThreadID) {
    uint nWidth, nHeight;
    gInputTexture.GetDimensions(nWidth, nHeight);
    if (nDispatchThreadID.x >= nWidth || nDispatchThreadID.y >= nHeight)
        return;
    
    float4 vecSource = gInputTexture.Load(int3(nDispatchThreadID.xy, 0));
    float2 vecUV = (float2(nDispatchThreadID.xy) + 0.5f) / float2(nWidth, nHeight);
    
    float2 vecPos = vecUV - 0.5f;
    vecPos.x *= (float) nWidth / (float) nHeight;
    
    float flDistance = length(vecPos);
    float flVignette = smoothstep(gRadius, gRadius + gSoftness, flDistance);
    
    float3 vecColor = vecSource.rgb * (1.f - flVignette * gStrength);
    
    gOutputTexture[nDispatchThreadID.xy] = float4(vecColor, vecSource.a);

}