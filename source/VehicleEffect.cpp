#include "pch.h"
#include "VehicleEffect.h"

namespace dae
{
	VehicleEffect::VehicleEffect(ID3D11Device* pDevice) :
		Effect(pDevice, L"resources/PosCol3D.fx")
	{
		m_pSpecularMapVariable = m_pEffect->GetVariableByName("gSpecularMap")->AsShaderResource();
		if (!m_pSpecularMapVariable->IsValid())
			std::wcout << L"m_pSpecularMapVariable not valid!" << std::endl;
		m_pGlossMapVariable = m_pEffect->GetVariableByName("gGlossinessMap")->AsShaderResource();
		if (!m_pGlossMapVariable->IsValid())
			std::wcout << L"m_pGlossMapVariable not valid!" << std::endl;
		m_pNormalMapVariable = m_pEffect->GetVariableByName("gNormalMap")->AsShaderResource();
		if (!m_pNormalMapVariable->IsValid())
			std::wcout << L"m_pNormalMapVariable not valid!" << std::endl;

		m_pUseNormalVariable = m_pEffect->GetVariableByName("gUseNormal")->AsScalar();
		if (!m_pUseNormalVariable->IsValid())
			std::wcout << L"m_pUseNormalVariable not valid!" << std::endl;

		m_pRenderModeIntVariable = m_pEffect->GetVariableByName("gRenderModeId")->AsScalar();
		if (!m_pRenderModeIntVariable->IsValid())
			std::wcout << L"m_pRenderModeIntVariable not valid!" << std::endl;
	}

	VehicleEffect::~VehicleEffect()
	{
		m_pRenderModeIntVariable->Release();
		m_pUseNormalVariable->Release();
		m_pSpecularMapVariable->Release();
		m_pGlossMapVariable->Release();
		m_pNormalMapVariable->Release();
	}

	void VehicleEffect::ToggleUseNormal() 
	{
		m_UseNormal = !m_UseNormal;
		m_pUseNormalVariable->AsScalar()->SetBool(m_UseNormal);
		const std::wstring truthString{ m_UseNormal ? L"On" : L"Off" };

		std::wcout << L"Normal map toggled: " << truthString << std::endl;
	}

	void VehicleEffect::SetRenderMode(int modeId)
	{
		m_pRenderModeIntVariable->SetInt(modeId);
	}
}
