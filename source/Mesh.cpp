#include "pch.h"

using namespace dae;

Mesh::Mesh(ID3D11Device* pDevice, Camera* pCamera, TextureStruct* pTextures, const std::string& fileName, Effect* pEffect) : 
	m_pCamera(pCamera), 
	m_pTextures{ pTextures },
	m_pEffect{ pEffect }
{
	/*vertices = {
		{{-3, 3, -2},{colors::White},  { 0.f, 0.f }},
		{{0, 3, -2},{colors::White},   { .5f, 0.f }},
		{{3, 3, -2},{colors::White},   { 1.f, 0.f }},
		{{-3, 0, -2}, {colors::White}, { 0.f, .5f }},
		{{0, 0, -2}, {colors::White},  { .5f, .5f }},
		{{3, 0, -2}, {colors::White},  { 1.f, .5f }},
		{{-3, -3, -2}, {colors::White},{ 0.f, 1.f }},
		{{0, -3, -2}, {colors::White}, { .5f, 1.f }},
		{{3, -3, -2},{colors::White},  { 1.f, 1.f }}
	};

	indices = { 3, 0, 4, 1, 5, 2, 6, 3, 7, 4, 8, 5 };*/

	if(pTextures->diffuse_texture)
	m_pEffect->SetDiffuseMap(pTextures->diffuse_texture);
	if (pTextures->specular_map)
	m_pEffect->SetSpecularMap(pTextures->specular_map);
	if (pTextures->glossiness_map)
	m_pEffect->SetGlossMap(pTextures->glossiness_map);
	if (pTextures->normal_map)
	m_pEffect->SetNormalMap(pTextures->normal_map);

	m_pTechnique = m_pEffect->GetTechnique();

	//Load Mesh Object
	Utils::ParseOBJ(fileName, vertices, indices);

	//Create vertex buffer
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(Vertex) * static_cast<uint32_t>(vertices.size());
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;
	bd.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = vertices.data();

	HRESULT result = pDevice->CreateBuffer(&bd, &initData, &m_pVertexBuffer);
	if (FAILED(result))
		return;

	//Create index buffer
	m_NumIndices = static_cast<uint32_t>(indices.size());
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(uint32_t) * m_NumIndices;
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bd.CPUAccessFlags = 0;
	bd.MiscFlags = 0;
	initData.pSysMem = indices.data();
	result = pDevice->CreateBuffer(&bd, &initData, &m_pIndexBuffer);
	if (FAILED(result))
		return;
}

Mesh::~Mesh()
{
	//delete m_pEffect;
	//m_pEffect = nullptr;

	m_pTechnique = nullptr;
	m_pIndexBuffer->Release();
	m_pDeviceContext = nullptr;
	m_pVertexBuffer->Release();
	m_pInputLayout = nullptr;
	m_pTextures = nullptr;
}

Mesh::Mesh(const Mesh& mesh) noexcept
{
	vertices = mesh.vertices;
	indices = mesh.indices;
	primitiveTopology = mesh.primitiveTopology;

	//vertices_out = mesh.vertices_out;
	m_pTextures = mesh.m_pTextures;
	worldMatrix = mesh.worldMatrix;
}

Mesh::Mesh(Mesh&& mesh) noexcept
{
	vertices = mesh.vertices;
	mesh.vertices.clear();

	indices = mesh.indices;
	mesh.indices.clear();

	primitiveTopology = mesh.primitiveTopology;

	//vertices_out = mesh.vertices_out;
	//mesh.vertices_out.clear();

	if (m_pTextures->diffuse_texture != nullptr)
		delete m_pTextures->diffuse_texture;
	m_pTextures->diffuse_texture = mesh.m_pTextures->diffuse_texture;
	mesh.m_pTextures->diffuse_texture = nullptr;

	if (m_pTextures->normal_map != nullptr)
		delete m_pTextures->normal_map;
	m_pTextures->normal_map = mesh.m_pTextures->normal_map;
	mesh.m_pTextures->normal_map = nullptr;

	if (m_pTextures->glossiness_map != nullptr)
		delete m_pTextures->glossiness_map;
	m_pTextures->glossiness_map = mesh.m_pTextures->glossiness_map;
	mesh.m_pTextures->glossiness_map = nullptr;

	if (m_pTextures->specular_map != nullptr)
		delete m_pTextures->specular_map;
	m_pTextures->specular_map = mesh.m_pTextures->specular_map;
	mesh.m_pTextures->specular_map = nullptr;

	worldMatrix = mesh.worldMatrix;
}

void Mesh::Render(ID3D11DeviceContext* pDeviceContext)
{
	//1. Set Primitive Topology
	pDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//2. Set Input Layout
	pDeviceContext->IASetInputLayout(m_pEffect->GetInputLayout());

	const Matrix worldViewProj{ worldMatrix * m_pCamera->viewMatrix * m_pCamera->projectionMatrix };
	m_pEffect->m_pMatWorldViewProjVariable->SetMatrix(worldViewProj.ReinterpretMatrix().get());

	m_pEffect->m_pMatWorldVariable->SetMatrix(worldMatrix.ReinterpretMatrix().get());

	m_pEffect->m_pMatCameraVariable->SetFloatVector(*cameraMatrix);

	//3. Set VertexBuffer
	constexpr UINT stride = sizeof(Vertex);
	constexpr UINT offset = 0;
	pDeviceContext->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &stride, &offset);

	//4. Set IndexBuffer
	pDeviceContext->IASetIndexBuffer(m_pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

	//5. Draw
	D3DX11_TECHNIQUE_DESC techDesc{};
	m_pEffect->GetTechnique()->GetDesc(&techDesc);
	for (UINT p{}; p < techDesc.Passes; ++p)
	{
		m_pEffect->GetTechnique()->GetPassByIndex(p)->Apply(0, pDeviceContext);
		pDeviceContext->DrawIndexed(m_NumIndices, 0, 0);
	}
}

void Mesh::SetTechnique(const RenderingTechnique& technique)
{
	renderingTechnique = technique;
	m_pEffect->SetTechnique(static_cast<int>(renderingTechnique));
}
