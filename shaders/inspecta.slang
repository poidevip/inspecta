
struct VSInput {
    [[vk::location(0)]]
    float3 inPosition;

    [[vk::location(1)]]
    float3 inColor;

    [[vk::location(2)]]
    float2 inTexCoord;

    [[vk::location(3)]]
    float3 inNormal;
};

struct UniformBuffer {
    float4x4 model;
    float4x4 view;
    float4x4 proj;

    float4 lightDirection;
    float4 lightColor;
    float4 ambientColor;

    float4 cameraPosition;
    float4 materialProperties;
};

[[vk::binding(0, 0)]]
ConstantBuffer<UniformBuffer> ubo;

struct VSOutput {
    float4 pos : SV_Position;

    [[vk::location(0)]]
    float3 color;

    [[vk::location(1)]]
    float2 fragTexCoord;

    [[vk::location(2)]]
    float3 normal;

    [[vk::location(3)]]
    float3 worldPosition;
};

[shader("vertex")]
VSOutput vertMain(VSInput input) {
    VSOutput output;

    float4 worldPosition = mul(
        ubo.model,
        float4(input.inPosition, 1.0)
    );

    output.pos = mul(
        ubo.proj,
        mul(ubo.view, worldPosition)
    );

    output.worldPosition = worldPosition.xyz;

    output.normal = normalize(
        mul((float3x3)ubo.model, input.inNormal)
    );

    output.color = input.inColor;
    output.fragTexCoord = input.inTexCoord;

    return output;
}

[[vk::binding(1, 0)]]
Sampler2D texture;

[shader("fragment")]
float4 fragMain(VSOutput input) : SV_Target {
    float4 albedo = texture.Sample(input.fragTexCoord);

    float3 normal = normalize(input.normal);

    float3 lightDirection =
        normalize(-ubo.lightDirection.xyz);

    float3 viewDirection = normalize(
        ubo.cameraPosition.xyz - input.worldPosition
    );

    // Diffuse lighting

    float diffuse = max(
        dot(normal, lightDirection),
        0.0
    );

    // Blinn-Phong specular lighting

    float3 halfwayDirection = normalize(
        lightDirection + viewDirection
    );

    float specular = 0.0;

    if (diffuse > 0.0) {
        specular = pow(
            max(dot(normal, halfwayDirection), 0.0),
            ubo.materialProperties.y
        );
    }

    specular *= ubo.materialProperties.x;

    // Combine lighting

    float3 ambient = ubo.ambientColor.rgb;

    float3 diffuseColor =
        ubo.lightColor.rgb * diffuse;

    float3 specularColor =
        ubo.lightColor.rgb * specular;

    float3 lighting =
        ambient + diffuseColor;

    float3 result =
        albedo.rgb * input.color * lighting +
        specularColor;

    return float4(result, albedo.a);
}
