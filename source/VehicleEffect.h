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

		void ToggleUseNormal() {
			m_UseNormal = !m_UseNormal;
			m_pUseNormalVariable->AsScalar()->SetBool(m_UseNormal);
			const std::wstring truthString{ m_UseNormal ? L"On" : L"Off" };

			std::wcout << L"Normal map toggled: " << truthString << std::endl;
		}

	private:
		bool m_UseNormal{ true };
	};
}

