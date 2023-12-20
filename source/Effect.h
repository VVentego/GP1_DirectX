#pragma once

namespace dae
{
	class Texture;

	class Effect
	{
	public:
		Effect(ID3D11Device* pDevice, const std::wstring& assetFile);
		~Effect();

		Effect(const Effect&) = delete;
		Effect(Effect&&) noexcept = delete;
		Effect& operator=(const Effect&) = delete;
		Effect& operator=(Effect&&) = delete;

		static ID3DX11Effect* LoadEffect(ID3D11Device* pDevice, const std::wstring& assetFile);

		ID3DX11Effect* GetEffect() { return m_pEffect; }
		ID3DX11EffectTechnique* GetTechnique();
		void SetTechnique(const int techniqueNr) { m_currentTechnique = techniqueNr; }
		ID3D11InputLayout* GetInputLayout() { return m_pInputLayout; }

		ID3DX11EffectMatrixVariable* m_pMatWorldViewProjVariable{};
		ID3DX11EffectMatrixVariable* m_pMatWorldVariable{};
		ID3DX11EffectVectorVariable* m_pMatCameraVariable{};
		void SetDiffuseMap(Texture* pDiffuseTexture);
		void SetSpecularMap(Texture* pSpecularTexture);
		void SetGlossMap(Texture* pGlossTexture);
		void SetNormalMap(Texture* pNormalTexture);
	private:
		ID3DX11Effect* m_pEffect{};
		ID3DX11EffectTechnique* m_pDefaultTechnique{};
		ID3DX11EffectTechnique* m_pLinearTechnique{};
		ID3DX11EffectTechnique* m_pAnisotropicTechnique{};
		ID3D11InputLayout* m_pInputLayout{};
		ID3DX11EffectShaderResourceVariable* m_pDiffuseMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pSpecularMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pGlossMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pNormalMapVariable{};
		int m_currentTechnique{};
	};
}

