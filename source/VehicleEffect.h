#pragma once
#include "Effect.h"
namespace dae
{
	class VehicleEffect final : public Effect
	{
	public:
		VehicleEffect(ID3D11Device* pDevice);
		~VehicleEffect();

		VehicleEffect(const VehicleEffect&) = delete;
		VehicleEffect(VehicleEffect&&) noexcept = delete;
		VehicleEffect& operator=(const VehicleEffect&) = delete;
		VehicleEffect& operator=(VehicleEffect&&) = delete;

		void ToggleUseNormal();

		void SetRenderMode(int modeId);

	private:
		bool m_UseNormal{ true };
		ID3DX11EffectScalarVariable* m_pRenderModeIntVariable{};
		int m_CurrentRenderingMode{};
	};
}

