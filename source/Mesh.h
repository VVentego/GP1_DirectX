#pragma once
#include "Camera.h"

namespace dae
{

	struct Vertex
	{
		Vector3 position{};
		//ColorRGB color{ colors::White };
		Vector2 uv{};
		Vector3 normal{};
		Vector3 tangent{};
		//Vector3 viewDirection{};
	};

	enum class PrimitiveTopology
	{
		TriangleList,
		TriangleStrip
	};

	enum struct FilteringTechnique
	{
		Point,
		Linear,
		Anisotropic
	};

	enum struct RenderMode
	{
		Combined,
		Lambert,
		Phong,
		LambertCosLaw
	};

	struct TextureStruct
	{
		Texture* diffuse_texture;
		Texture* normal_map;
		Texture* glossiness_map;
		Texture* specular_map;
	};

	struct Mesh
	{
		Mesh(ID3D11Device* pDevice, Camera* pCamera, TextureStruct* pTextures, const std::string& fileName, Effect* pEffect);
		~Mesh();
		Mesh(const Mesh& mesh) noexcept;
		Mesh(Mesh&& mesh) noexcept;
		Mesh& operator=(const Mesh& mesh) noexcept { return *this = Mesh(mesh); }
		Mesh& operator=(Mesh&& mesh) noexcept { return *this = Mesh(mesh); }

		void Render(ID3D11DeviceContext* pDeviceContext);
		void SetTechnique(const FilteringTechnique& technique);
		void SetRenderMode(const RenderMode& mode);

		Effect* m_pEffect{};
		ID3D11DeviceContext* m_pDeviceContext{};
		ID3D11Buffer* m_pVertexBuffer{};
		ID3DX11EffectTechnique* m_pTechnique{};
		ID3D11InputLayout* m_pInputLayout{};
		ID3D11Buffer* m_pIndexBuffer{};
		uint32_t m_NumIndices{};

		std::vector<Vertex> vertices{};
		std::vector<uint32_t> indices{};
		PrimitiveTopology primitiveTopology{ PrimitiveTopology::TriangleStrip };
		FilteringTechnique filteringTechnique{ FilteringTechnique::Point };
		RenderMode renderMode{ RenderMode::Combined };

		TextureStruct* m_pTextures{};

		Matrix worldMatrix{};
		Camera* m_pCamera{};
		float m_TotalRotationAngle{};
		const float* cameraMatrix[3]{ &m_pCamera->origin.x, &m_pCamera->origin.y, &m_pCamera->origin.z };
	};
}

