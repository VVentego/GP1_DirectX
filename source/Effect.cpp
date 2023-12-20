#include "pch.h"
#include "Effect.h"

namespace dae
{
	Effect::Effect(ID3D11Device* pDevice, const std::wstring& assetFile) :
		m_pEffect{ LoadEffect(pDevice, assetFile) }
	{
		m_pDefaultTechnique = m_pEffect->GetTechniqueByName("DefaultTechnique");
		if (!m_pDefaultTechnique->IsValid())
			std::wcout << L"Technique not valid!\n";
		m_pLinearTechnique = m_pEffect->GetTechniqueByName("LinearTechnique");
		if (!m_pLinearTechnique->IsValid())
			std::wcout << L"Technique not valid!\n";
		m_pAnisotropicTechnique = m_pEffect->GetTechniqueByName("AnisotropicTechnique");
		if (!m_pAnisotropicTechnique->IsValid())
			std::wcout << L"Technique not valid!\n";


		//Create input layout
		D3DX11_PASS_DESC passDesc{};
		m_pDefaultTechnique->GetPassByIndex(0)->GetDesc(&passDesc);
		m_pMatWorldViewProjVariable = m_pEffect->GetVariableByName("gWorldViewProj")->AsMatrix();
		if (!m_pMatWorldViewProjVariable->IsValid())
			std::wcout << L"m_pMatWorldViewProjVariable not valid!\n";
		
		m_pMatWorldVariable = m_pEffect->GetVariableByName("gWorldMatrix")->AsMatrix();
		if (!m_pMatWorldVariable->IsValid())
			std::wcout << L"m_pMatWorldVariable is not valid!\n";

		m_pMatCameraVariable = m_pEffect->GetVariableByName("gCameraPosition")->AsVector();
		if (!m_pMatWorldVariable->IsValid())
			std::wcout << L"m_pMatCameraVariable is not valid!\n";
		//Create Vertex Layout
		static constexpr uint32_t numElements{ 4 };
		D3D11_INPUT_ELEMENT_DESC vertexDesc[numElements]{};

		vertexDesc[0].SemanticName = "POSITION";
		vertexDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
		vertexDesc[0].AlignedByteOffset = 0;
		vertexDesc[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

		vertexDesc[1].SemanticName = "TEXCOORD";
		vertexDesc[1].Format = DXGI_FORMAT_R32G32_FLOAT;
		vertexDesc[1].AlignedByteOffset = 12;
		vertexDesc[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

		vertexDesc[2].SemanticName = "NORMAL";
		vertexDesc[2].Format = DXGI_FORMAT_R32G32B32_FLOAT;
		vertexDesc[2].AlignedByteOffset = 20;
		vertexDesc[2].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

		vertexDesc[3].SemanticName = "TANGENT";
		vertexDesc[3].Format = DXGI_FORMAT_R32G32B32_FLOAT;
		vertexDesc[3].AlignedByteOffset = 32;
		vertexDesc[3].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

		const HRESULT result = pDevice->CreateInputLayout(
			vertexDesc,
			numElements,
			passDesc.pIAInputSignature,
			passDesc.IAInputSignatureSize,
			&m_pInputLayout);

		if (FAILED(result))
			return;

		m_pDiffuseMapVariable = m_pEffect->GetVariableByName("gDiffuseMap")->AsShaderResource();
		if (!m_pDiffuseMapVariable->IsValid())
			std::wcout << L"m_pDiffuseMapVariable not valid!\n";
		m_pSpecularMapVariable = m_pEffect->GetVariableByName("gSpecularMap")->AsShaderResource();
		if (!m_pSpecularMapVariable->IsValid())
			std::wcout << L"m_pSpecularMapVariable not valid!\n";
		m_pGlossMapVariable = m_pEffect->GetVariableByName("gGlossinessMap")->AsShaderResource();
		if (!m_pGlossMapVariable->IsValid())
			std::wcout << L"m_pGlossMapVariable not valid!\n";
		m_pNormalMapVariable = m_pEffect->GetVariableByName("gNormalMap")->AsShaderResource();
		if (!m_pNormalMapVariable->IsValid())
			std::wcout << L"m_pNormalMapVariable not valid!\n";
	}

	Effect::~Effect()
	{
		m_pMatWorldViewProjVariable->Release();
		m_pMatWorldVariable->Release();
		m_pMatCameraVariable->Release();
		m_pDiffuseMapVariable->Release();
		m_pSpecularMapVariable->Release();
		m_pGlossMapVariable->Release();
		m_pNormalMapVariable->Release();
		m_pInputLayout->Release();
		m_pDefaultTechnique->Release();
		m_pLinearTechnique->Release();
		m_pAnisotropicTechnique->Release();
		m_pEffect->Release();
	}

	ID3DX11Effect* Effect::LoadEffect(ID3D11Device* pDevice, const std::wstring& assetFile)
	{
		HRESULT result{};
		ID3D10Blob* pErrorBlob{ nullptr };
		ID3DX11Effect* pEffect{ nullptr };

		DWORD shaderFlags = 0;
#if defined(DEBUG) || defined(_DEBUG)
		shaderFlags |= D3DCOMPILE_DEBUG;
		shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

		result = D3DX11CompileEffectFromFile(assetFile.c_str(),
			nullptr,
			nullptr,
			shaderFlags,
			0,
			pDevice,
			&pEffect,
			&pErrorBlob);

		if (FAILED(result))
		{
			if (pErrorBlob != nullptr)
			{
				const char* pErrors = static_cast<char*>(pErrorBlob->GetBufferPointer());

				std::wstringstream ss;
				for (unsigned int i{}; i < pErrorBlob->GetBufferSize(); ++i)
					ss << pErrors[i];

				OutputDebugStringW(ss.str().c_str());
				pErrorBlob->Release();
				pErrorBlob = nullptr;

				std::wcout << ss.str() << std::endl;
			}
			else
			{
				std::wstringstream ss;
				ss << "EffectLoader: Failed to CreateEffectFromFile!\nPath: " << assetFile;
				std::wcout << ss.str() << std::endl;
				return nullptr;
			}
		}

		return pEffect;
	}

	ID3DX11EffectTechnique* Effect::GetTechnique() 
	{
		switch (m_currentTechnique)
		{
		case 0:
			return m_pDefaultTechnique;
			break;
		case 1:
			return m_pLinearTechnique;
			break;
		case 2:
			return m_pAnisotropicTechnique;
			break;
		default:
			return m_pDefaultTechnique;
		}
	}

	void Effect::SetDiffuseMap(Texture* pDiffuseTexture)
	{
		if (m_pDiffuseMapVariable)
			m_pDiffuseMapVariable->SetResource(pDiffuseTexture->GetSRV());
	}
	void Effect::SetSpecularMap(Texture* pSpecularTexture)
	{
		if (m_pSpecularMapVariable)
			m_pSpecularMapVariable->SetResource(pSpecularTexture->GetSRV());
	}
	void Effect::SetGlossMap(Texture* pGlossTexture)
	{
		if (m_pGlossMapVariable)
			m_pGlossMapVariable->SetResource(pGlossTexture->GetSRV());
	}
	void Effect::SetNormalMap(Texture* pNormalTexture)
	{
		if (m_pNormalMapVariable)
			m_pNormalMapVariable->SetResource(pNormalTexture->GetSRV());
	}
}
