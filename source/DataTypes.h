#pragma once
#include "Math.h"
#include "vector"
#include "Texture.h"

namespace dae
{
	struct Vertex
	{
		Vector3 position{};
		ColorRGB color{colors::White};
		Vector2 uv{}; //W2
		Vector3 normal{}; //W4
		Vector3 tangent{}; //W4
		Vector3 viewDirection{}; //W4
	};

	struct Vertex_Out
	{
		Vector4 position{};
		ColorRGB color{ colors::White };
		Vector2 uv{};
		Vector3 normal{};
		Vector3 tangent{};
		Vector3 viewDirection{};
	};

	enum class PrimitiveTopology
	{
		TriangleList,
		TriangleStrip
	};

	class Mesh
	{
		Mesh(ID3D11Device* device) : m_pDevice(device)
		{
		}

		~Mesh()
		{
			m_pDevice = nullptr;
		}

		Mesh(const Mesh& mesh)
		{
			m_pDevice = mesh.m_pDevice;
			vertices = mesh.vertices;
			indices = mesh.indices;
			primitiveTopology = mesh.primitiveTopology;

			vertices_out = mesh.vertices_out;
			diffuse_texture = mesh.diffuse_texture;
			normal_map = mesh.normal_map;
			glossiness_map = mesh.glossiness_map;
			specular_map = mesh.specular_map;
			worldMatrix = mesh.worldMatrix;
		}

		Mesh(Mesh&& mesh)
		{
			m_pDevice = mesh.m_pDevice;
			m_pDevice = nullptr;
			
			vertices = mesh.vertices;
			mesh.vertices.clear();

			indices = mesh.indices;
			mesh.indices.clear();

			primitiveTopology = mesh.primitiveTopology;

			vertices_out = mesh.vertices_out;
			mesh.vertices_out.clear();

			if (diffuse_texture != nullptr)
				delete diffuse_texture;
			diffuse_texture = mesh.diffuse_texture;
			mesh.diffuse_texture = nullptr;

			if (normal_map != nullptr)
				delete normal_map;
			normal_map = mesh.normal_map;
			mesh.normal_map = nullptr;

			if (glossiness_map != nullptr)
				delete glossiness_map;
			glossiness_map = mesh.glossiness_map;
			mesh.glossiness_map = nullptr;

			if (specular_map != nullptr)
				delete specular_map;
			specular_map = mesh.specular_map;
			mesh.specular_map = nullptr;

			worldMatrix = mesh.worldMatrix;
		}

		Mesh& operator=(const Mesh& mesh) { return *this = Mesh(mesh); }
		
		Mesh& operator=(Mesh&& mesh) { return *this = Mesh(mesh); }

		ID3D11Device* m_pDevice{};
		std::vector<Vertex> vertices{};
		std::vector<uint32_t> indices{};
		PrimitiveTopology primitiveTopology{ PrimitiveTopology::TriangleStrip };

		std::vector<Vertex_Out> vertices_out{};
		Texture* diffuse_texture{ nullptr };
		Texture* normal_map{ nullptr };
		Texture* glossiness_map{ nullptr };
		Texture* specular_map{ nullptr };
		Matrix worldMatrix{};
	};

#pragma region LIGHT
	enum class LightType
	{
		Point,
		Directional
	};

	struct Light
	{
		Vector3 origin{};
		Vector3 direction{};
		ColorRGB color{};
		float intensity{};

		LightType type{};
	};
#pragma endregion
}
