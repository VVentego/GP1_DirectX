#include "pch.h"
#include "Texture.h"
#include "Vector2.h"
#include <SDL_image.h>

#include <iostream>

namespace dae
{
	Texture::Texture(SDL_Surface* pSurface, ID3D11Device* pDevice, ID3D11DeviceContext* pDeviceContext) :
		m_pSurface{ pSurface },
		m_pSurfacePixels{ (uint32_t*)pSurface->pixels }
	{
		DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;
		D3D11_TEXTURE2D_DESC desc{};
		desc.Width = pSurface->w;
		desc.Height = pSurface->h;
		desc.MipLevels = 1;
		desc.ArraySize = 1;
		desc.Format = format;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Usage = D3D11_USAGE_DEFAULT;
		desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		desc.CPUAccessFlags = 0;
		desc.MiscFlags = 0;

		D3D11_SUBRESOURCE_DATA initData;
		initData.pSysMem = pSurface->pixels;
		initData.SysMemPitch = static_cast<UINT>(pSurface->pitch);
		initData.SysMemSlicePitch = static_cast<UINT>(pSurface->h * pSurface->pitch);

		HRESULT hr = pDevice->CreateTexture2D(&desc, &initData, &m_pResource);
		SDL_FreeSurface(m_pSurface);

		if (FAILED(hr))
			return;


		D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc{};
		SRVDesc.Format = format;
		SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		SRVDesc.Texture2D.MipLevels = -1;


		hr = pDevice->CreateShaderResourceView(m_pResource, &SRVDesc, &m_pSRV);
		if (FAILED(hr))
			return;
		
		pDeviceContext->GenerateMips(m_pSRV);
	}

	Texture::~Texture()
	{
		if(m_pSRV)
			m_pSRV->Release();
		if(m_pResource)
			m_pResource->Release();
	}

	Texture* Texture::LoadFromFile(const std::string& path, ID3D11Device* pDevice, ID3D11DeviceContext* pDeviceContext)
	{
		//TODO
		//Load SDL_Surface using IMG_LOAD
		//Create & Return a new Texture Object (using SDL_Surface)
		SDL_Surface* temp { IMG_Load(path.c_str()) };
		SDL_Surface* optimisedSurface{ nullptr };

		optimisedSurface = SDL_ConvertSurface(temp, temp->format, 0);

		SDL_FreeSurface(temp);

		return new Texture(optimisedSurface, pDevice, pDeviceContext);
	}

	ColorRGB Texture::Sample(const Vector2& uv) const
	{
		//TODO
		//Sample the correct texel for the given uv
		
		const float u{ std::ranges::clamp(uv.x, .0f, 1.f) };
		const float v{ std::ranges::clamp(uv.y, .0f, 1.f) };

		const int texCoordX{ static_cast<int>(m_pSurface->w * u + .5f) };
		const int texCoordY{ static_cast<int>(m_pSurface->h * v + .5f) };

		const int pixelIndex{ texCoordY * m_pSurface->w + texCoordX};

		Uint8 r{};
		Uint8 g{};
		Uint8 b{};

		SDL_GetRGB(m_pSurfacePixels[pixelIndex], m_pSurface->format, &r, &g, &b);

		float red{ static_cast<float>(r) };
		float green{ static_cast<float>(g) };
		float blue{ static_cast<float>(b) };

		red /= 255.f;
		green /= 255.f;
		blue /= 255.f;

		return ColorRGB{ red, green, blue };
	}
}