#include "postprocess_common.hlsl"

static const float gSaturation = 1.2f;
static const float gContrast = 1.05f;

[numthreads(8, 8, 1)]
void main( uint3 nDispatchThreadID : SV_DispatchThreadID ) {
    uint nWidth, nHeight;
    gInputTexture.GetDimensions(nWidth, nHeight);
    if (nDispatchThreadID.x >= nWidth || nDispatchThreadID.y >= nHeight)
        return;
    
    float4 vecSource = gInputTexture.Load(int3(nDispatchThreadID.xy, 0));
    float3 vecColor = vecSource.rgb;
    
    float flLuma = dot(vecColor, float3(0.2126f, 0.7152f, 0.0722f));
    
    vecColor = lerp(float3(flLuma, flLuma, flLuma), vecColor, gSaturation);
    vecColor = lerp(float3(.5f, .5f, .5f), vecColor, gContrast);

    gOutputTexture[nDispatchThreadID.xy] = float4(saturate(vecColor), vecSource.a);
}