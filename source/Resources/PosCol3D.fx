float4x4 gWorldViewProj : WorldViewProjection;

Texture2D gDiffuseMap : DiffuseMap;
Texture2D gSpecularMap : SpecularMap;
Texture2D gGlossinessMap : GlossinessMap;
Texture2D gNormalMap : NormalMap;
float4x4 gWorldMatrix : WORLD;
vector gCameraPosition : CAMERA;
float3 gLightDirection = float3(.557f, -.557f, 557.f);
float gLightIntensity = 7.f;
float3 gAmbient = float3(.03f, .03f, .03f);
int gRenderModeId = 0;

bool gUseNormal = true;

RasterizerState gRasterizerState
{
    CullMode = back;
    FrontCounterClockwise = false;
};

BlendState gBlendState
{
    BlendEnable[0] = false;
};
DepthStencilState gDepthStencilState
{
    DepthEnable = true;
    DepthWriteMask = 1;
    DepthFunc = less;
    StencilEnable = false;

    StencilReadMask = 0x0F;
    StencilWriteMask = 0x0F;

    FrontFaceStencilFunc = always;
    BackFaceStencilFunc = always;

    FrontFaceStencilDepthFail = keep;
    BackFaceStencilDepthFail = keep;

    FrontFaceStencilPass = keep;
    BackFaceStencilPass = keep;

    FrontFaceStencilFail = keep;
    BackFaceStencilFail = keep;
};

//--------------------------------------------------
//  Input/output structs
//--------------------------------------------------
struct VS_INPUT
{
    float3 Position : POSITION;
    float2 UV : TEXCOORD;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
};

struct VS_OUTPUT
{
    float4 Position : SV_Position;
    float4 WorldPosition : TEXCOORD0;
    float2 UV : TEXCOORD1;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
};

SamplerState samPoint
{
    Filter = MIN_MAG_MIP_POINT;
    AddressU = Wrap; //or Mirror, Clamp, Border
    AddressV = Wrap; //or Mirror, Clamp, Border
};

SamplerState samLinear
{
    Filter = MIN_MAG_MIP_LINEAR;
    AddressU = Wrap; //or Mirror, Clamp, Border
    AddressV = Wrap; //or Mirror, Clamp, Border
};

SamplerState samAnisotropic
{
    Filter = ANISOTROPIC;
    AddressU = Wrap; //or Mirror, Clamp, Border
    AddressV = Wrap; //or Mirror, Clamp, Border
};

//--------------------------------------------------
//  Vertex Shader
//--------------------------------------------------

VS_OUTPUT VS(VS_INPUT input)
{
    VS_OUTPUT output = (VS_OUTPUT) 0;
    output.Position = mul(float4(input.Position, 1.f), gWorldViewProj);
    output.WorldPosition = mul(float4(input.Position, 1.f), gWorldMatrix);
    output.Normal = mul(normalize(input.Normal), (float3x3) gWorldMatrix);
    output.Normal = normalize(output.Normal);
    output.Tangent = mul(normalize(input.Tangent), (float3x3) gWorldMatrix);
    output.Tangent = normalize(output.Tangent);

    output.UV = input.UV;
    return output;
}

//--------------------------------------------------
//  Pixel Shader
//--------------------------------------------------
float4 normalMap(VS_OUTPUT input, SamplerState samState)
{
    float3 binormal = cross(input.Normal, input.Tangent);
    float4x4 tangentSpaceAxis = float4x4(input.Tangent.x, input.Tangent.y, input.Tangent.z, 0, binormal.x, binormal.y, binormal.z, 0, input.Normal.x, input.Normal.y, input.Normal.z, 0, 0, 0, 0, 0);

    float4 normalMapColor = gNormalMap.Sample(samState, input.UV);
    normalMapColor = 2.f * normalMapColor - float4(1.f, 1.f, 1.f, .0f);
    
    return mul(normalMapColor, tangentSpaceAxis);
}

float3 phong(VS_OUTPUT input, float3 viewDirection, SamplerState samState)
{
    const float shininess = 25.f;
    
    float3 reflectVector = reflect(normalize(gLightDirection), input.Normal);
    float cosA = dot(reflectVector, viewDirection);
    cosA = max(0.f, cosA);
    
    float4 specularValue = gSpecularMap.Sample(samState, input.UV);
    float4 glossinessValue = gGlossinessMap.Sample(samState, input.UV);
    
    float exp = (glossinessValue.r + glossinessValue.g + glossinessValue.b) / 3.f * shininess;
    return float3(specularValue.xyz * pow(cosA, exp));
}

float3 lambert(float kd, float4 cd)
{
    float pi = 3.141592653589793f;
    float3 result = kd * cd.xyz;
    
    return result / pi;
}

float4 PSP(VS_OUTPUT input) : SV_TARGET
{
    float3 invViewDirection = normalize(gCameraPosition.xyz - input.WorldPosition.xyz);
    float diffuseReflectance = 7.f;
    
    if(gUseNormal == true)
        input.Normal = normalMap(input, samPoint).xyz;
    
    float3 phongResult = phong(input, invViewDirection, samPoint);
    
    float3 lambertResult = lambert(diffuseReflectance, gDiffuseMap.Sample(samPoint, input.UV));
    
    float lambertCosLaw = dot(input.Normal, normalize(-gLightDirection));

    lambertCosLaw = saturate(lambertCosLaw);
    
    switch (gRenderModeId)
    {
        //Combined render mode
        default:
        case 0:
            float4 result = float4(lambertResult, 1.f) + float4(phongResult, 0.f);
            
            result *= lambertCosLaw;
            result.xyz += gAmbient;
            
            result = saturate(result);
            
            return result;
            break;
        //Lambert render mode
        case 1:
            float4 result1 = float4(lambertResult, 1.f);
            result1 *= lambertCosLaw;
            result1.xyz += gAmbient;
        
            result1 = saturate(result1);
        
            return result1 * lambertCosLaw;
            break;
        //Phong render mode
        case 2:
            float4 result2 = float4(phongResult, 1.f);
            result2 *= lambertCosLaw;
            result2.xyz += gAmbient;
        
            result2 = saturate(result2);
        
            return result2;
            break;
        //LambertCosLaw render mode
        case 3:
            float4 result3 = float4(lambertCosLaw, lambertCosLaw, lambertCosLaw, 1.f);
            result3 = saturate(result3);
        
            return result3;
            break;
    }
}

float4 PSL(VS_OUTPUT input) : SV_TARGET
{
    float3 invViewDirection = normalize(gCameraPosition.xyz - input.WorldPosition.xyz);
    float diffuseReflectance = 7.f;
    
    if (gUseNormal == true)
    input.Normal = normalMap(input, samLinear).xyz;
    
    float3 phongResult = phong(input, invViewDirection, samLinear);
    
    float3 lambertResult = lambert(diffuseReflectance, gDiffuseMap.Sample(samLinear, input.UV));
    
    float lambertCosLaw = dot(input.Normal, normalize(-gLightDirection));

    lambertCosLaw = saturate(lambertCosLaw);
    
    switch (gRenderModeId)
    {
        //Combined render mode
        default:
        case 0:
            float4 result = float4(lambertResult, 1.f) + float4(phongResult, 0.f);
            
            result *= lambertCosLaw;
            result.xyz += gAmbient;
            
            result = saturate(result);
            
            return result;
            break;
        //Lambert render mode
        case 1:
            float4 result1 = float4(lambertResult, 1.f);
            result1 *= lambertCosLaw;
            result1.xyz += gAmbient;
        
            result1 = saturate(result1);
        
            return result1 * lambertCosLaw;
            break;
        //Phong render mode
        case 2:
            float4 result2 = float4(phongResult, 1.f);
            result2 *= lambertCosLaw;
            result2.xyz += gAmbient;
        
            result2 = saturate(result2);
        
            return result2;
            break;
        //LambertCosLaw render mode
        case 3:
            float4 result3 = float4(lambertCosLaw, lambertCosLaw, lambertCosLaw, 1.f);
            result3 = saturate(result3);
        
            return result3;
            break;
    }
}

float4 PSA(VS_OUTPUT input) : SV_TARGET
{
    float3 invViewDirection = normalize(gCameraPosition.xyz - input.WorldPosition.xyz);
    float diffuseReflectance = 7.f;
    
    if (gUseNormal == true)
    input.Normal = normalMap(input, samAnisotropic).xyz;
    
    float3 phongResult = phong(input, invViewDirection, samAnisotropic);
    
    float3 lambertResult = lambert(diffuseReflectance, gDiffuseMap.Sample(samAnisotropic, input.UV));
    
    float lambertCosLaw = dot(input.Normal, normalize(-gLightDirection));

    lambertCosLaw = saturate(lambertCosLaw);
    
    switch (gRenderModeId)
    {
        //Combined render mode
        default:
        case 0:
            float4 result = float4(lambertResult, 1.f) + float4(phongResult, 0.f);
            
            result *= lambertCosLaw;
            result.xyz += gAmbient;
            
            result = saturate(result);
            
            return result;
            break;
        //Lambert render mode
        case 1:
            float4 result1 = float4(lambertResult, 1.f);
            result1 *= lambertCosLaw;
            result1.xyz += gAmbient;
        
            result1 = saturate(result1);
        
            return result1 * lambertCosLaw;
            break;
        //Phong render mode
        case 2:
            float4 result2 = float4(phongResult, 1.f);
            result2 *= lambertCosLaw;
            result2.xyz += gAmbient;
        
            result2 = saturate(result2);
        
            return result2;
            break;
        //LambertCosLaw render mode
        case 3:
            float4 result3 = float4(lambertCosLaw, lambertCosLaw, lambertCosLaw, 1.f);
            result3 = saturate(result3);
        
            return result3;
            break;
    }
}

//--------------------------------------------------
//  Technique
//--------------------------------------------------
technique11 DefaultTechnique
{
    pass P0
    {
        SetRasterizerState(gRasterizerState);
        SetDepthStencilState(gDepthStencilState, 0);
        SetBlendState(gBlendState, float4(0.f, 0.f, 0.f, 0.f), 0xFFFFFFFF);
        SetVertexShader( CompileShader( vs_5_0, VS() ) );
        SetGeometryShader( NULL );
        SetPixelShader( CompileShader( ps_5_0, PSP() ) );
    }
}

technique11 LinearTechnique
{
    pass P0
    {
        SetRasterizerState(gRasterizerState);
        SetDepthStencilState(gDepthStencilState, 0);
        SetBlendState(gBlendState, float4(0.f, 0.f, 0.f, 0.f), 0xFFFFFFFF);
        SetVertexShader(CompileShader(vs_5_0, VS()));
        SetGeometryShader(NULL);
        SetPixelShader(CompileShader(ps_5_0, PSL()));
    }
}

technique11 AnisotropicTechnique
{
    pass P0
    {
        SetRasterizerState(gRasterizerState);
        SetDepthStencilState(gDepthStencilState, 0);
        SetBlendState(gBlendState, float4(0.f, 0.f, 0.f, 0.f), 0xFFFFFFFF);
        SetVertexShader(CompileShader(vs_5_0, VS()));
        SetGeometryShader(NULL);
        SetPixelShader(CompileShader(ps_5_0, PSA()));
    }
}

