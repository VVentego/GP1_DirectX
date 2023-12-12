#pragma once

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

	std::shared_ptr<ID3DX11Effect> GetEffect() { return m_pEffect; }
	ID3DX11EffectTechnique* GetTechnique() { return m_pTechnique; }
private:
	std::shared_ptr<ID3DX11Effect> m_pEffect{};
	ID3DX11EffectTechnique* m_pTechnique{};
};

