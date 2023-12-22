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
	};
}

