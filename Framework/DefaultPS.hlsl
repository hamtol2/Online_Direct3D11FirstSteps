struct VSOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

// Texture.
Texture2D baseColorTexture : register(t0);

// Sampler.
SamplerState baseColorSampler : register(s0);

float4 main(VSOutput input) : SV_TARGET
{
    float4 baseColor = baseColorTexture.Sample(baseColorSampler, input.uv);
    
	//return float4(1.0f, 1.0f, 1.0f, 1.0f);
    return baseColor;
}