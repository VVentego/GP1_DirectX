#pragma once
#include "Camera.h"

namespace dae
{
	class Mesh
	{
	public:
		Mesh(ID3D11Device* pDevice, Camera* pCamera);
		~Mesh();
		Mesh(const Mesh& mesh) noexcept;
		Mesh(Mesh&& mesh) noexcept;
		Mesh& operator=(const Mesh& mesh) noexcept { return *this = Mesh(mesh); }
		Mesh& operator=(Mesh&& mesh) noexcept { return *this = Mesh(mesh); }

		void Render(ID3D11DeviceContext* pDeviceContext);

		struct Vertex
		{
			Vector3 position{};
			ColorRGB color{ colors::White };
			Vector2 uv{};
			//Vector3 normal{};
			//Vector3 tangent{};
			//Vector3 viewDirection{};
		};

		//struct Vertex_Out
		//{
		//	Vector4 position{};
		//	ColorRGB color{ colors::White };
		//	Vector2 uv{};
		//	Vector3 normal{};
		//	Vector3 tangent{};
		//	Vector3 viewDirection{};
		//};

		enum class PrimitiveTopology
		{
			TriangleList,
			TriangleStrip
		};
		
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

		//std::vector<Vertex_Out> vertices_out{};
		Texture* diffuse_texture{ nullptr };
		Texture* normal_map{ nullptr };
		Texture* glossiness_map{ nullptr };
		Texture* specular_map{ nullptr };
		Matrix worldMatrix{};
		Camera* m_pCamera{};
	};
}

