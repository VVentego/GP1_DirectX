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

		virtual ID3DX11Effect* GetEffect() { return m_pEffect; }
		virtual ID3DX11EffectTechnique* GetTechnique();
		virtual void SetTechnique(const int techniqueNr) { m_CurrentFilteringTechnique = techniqueNr; }
		virtual ID3D11InputLayout* GetInputLayout() { return m_pInputLayout; }

		ID3DX11EffectMatrixVariable* m_pMatWorldViewProjVariable{};
		ID3DX11EffectMatrixVariable* m_pMatWorldVariable{};
		ID3DX11EffectVectorVariable* m_pMatCameraVariable{};
		virtual void SetDiffuseMap(Texture* pDiffuseTexture);
		virtual void SetSpecularMap(Texture* pSpecularTexture);
		virtual void SetGlossMap(Texture* pGlossTexture);
		virtual void SetNormalMap(Texture* pNormalTexture);

	protected:
		ID3DX11Effect* m_pEffect{};
		ID3DX11EffectTechnique* m_pDefaultTechnique{};
		ID3DX11EffectTechnique* m_pLinearTechnique{};
		ID3DX11EffectTechnique* m_pAnisotropicTechnique{};
		ID3D11InputLayout* m_pInputLayout{};
		ID3DX11EffectShaderResourceVariable* m_pDiffuseMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pSpecularMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pGlossMapVariable{};
		ID3DX11EffectShaderResourceVariable* m_pNormalMapVariable{};
		ID3DX11EffectScalarVariable* m_pUseNormalVariable{};
		int m_CurrentFilteringTechnique{};
	};
}

