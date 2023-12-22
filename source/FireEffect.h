#pragma once
#include "Effect.h"
namespace dae
{
    class FireEffect final : public Effect
    {
    public:
        FireEffect(ID3D11Device* pDevice);
        ~FireEffect() = default;

        FireEffect(const FireEffect&) = delete;
        FireEffect(FireEffect&&) noexcept = delete;
        FireEffect& operator=(const FireEffect&) = delete;
        FireEffect& operator=(FireEffect&&) = delete;

        //ID3DX11EffectTechnique* GetTechnique() override { return m_pDefaultTechnique; }
        //void SetTechnique(const int techniqueNr) override { ; }
    };
}

