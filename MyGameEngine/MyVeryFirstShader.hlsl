struct VS_IN
{
    float4 pos : POSITION; // Áûכמ POSITION0
    float4 col : COLOR; // Áûכמ COLOR0
};

struct PS_IN
{
    float4 pos : SV_POSITION;
    float4 col : COLOR;
};

PS_IN VSMain(VS_IN input)
{
    PS_IN output;
    output.pos = input.pos;
    output.col = input.col;
    return output;
}

float4 PSMain(PS_IN input) : SV_Target
{
    return input.col;
}