#pragma once

class Effect
{
public:
	Effect(ID3DX11Effect* effect);
	~Effect();

	Effect(const Effect&) = delete;
	Effect(Effect&&) noexcept = delete;
	Effect& operator=(const Effect&) = delete;
	Effect& operator=(Effect&&) = delete;

	static ID3DX11Effect* LoadEffect(ID3D11Device* pDevice, const std::wstring& assetFile);



private:
	std::shared_ptr<ID3DX11Effect> m_pEffect{};
	ID3DX11EffectTechnique* m_pTechnique{};
};

