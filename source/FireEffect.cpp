#include "pch.h"
#include "FireEffect.h"
namespace dae
{
	FireEffect::FireEffect(ID3D11Device* pDevice) :
		Effect(pDevice, L"resources/FireFX.fx")
	{
	}
}