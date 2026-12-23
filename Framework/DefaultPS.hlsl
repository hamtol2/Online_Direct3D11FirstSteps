struct VSOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};

float4 main(VSOutput input) : SV_TARGET
{
	//return float4(1.0f, 1.0f, 1.0f, 1.0f);
    return input.color;
}