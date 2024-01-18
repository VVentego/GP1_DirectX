#include "pch.h"
#include "Renderer.h"
using namespace dae;

namespace dae {

	Renderer::Renderer(SDL_Window* pWindow) :
		m_pWindow(pWindow)
	{
		//Initialize
		SDL_GetWindowSize(pWindow, &m_Width, &m_Height);

		//Initialize DirectX pipeline
		const HRESULT result = InitializeDirectX();
		if (result == S_OK)
		{
			m_IsInitialized = true;
			std::cout << "DirectX is initialized and ready!\n";
			std::cout << "Press F8 to change render modes.\n";
		}
		else
		{
			std::cout << "DirectX initialization failed!\n";
		}
		m_pCamera = std::make_unique<Camera>(Vector3{ 0,0, -50.f }, 45, static_cast<float>(m_Width) / m_Height);

		m_pVehicleTextures.diffuse_texture = Texture::LoadFromFile("resources/vehicle_diffuse.png", m_pDevice, m_pDeviceContext);
		m_pVehicleTextures.specular_map = Texture::LoadFromFile("resources/vehicle_specular.png", m_pDevice, m_pDeviceContext);
		m_pVehicleTextures.glossiness_map = Texture::LoadFromFile("resources/vehicle_gloss.png", m_pDevice, m_pDeviceContext);
		m_pVehicleTextures.normal_map = Texture::LoadFromFile("resources/vehicle_normal.png", m_pDevice, m_pDeviceContext);

		m_pVehicleEffect = std::make_shared<VehicleEffect>(m_pDevice);
		m_pMeshes.push_back(new Mesh(m_pDevice, m_pCamera.get(), &m_pVehicleTextures, "resources/vehicle.obj", m_pVehicleEffect.get()));

		m_pFireTextures.diffuse_texture = Texture::LoadFromFile("resources/fireFX_Diffuse.png", m_pDevice, m_pDeviceContext);

		m_pFireEffect = std::make_shared<FireEffect>(m_pDevice);
		m_pMeshes.push_back(new Mesh(m_pDevice, m_pCamera.get(), &m_pFireTextures, "resources/fireFX.obj", m_pFireEffect.get()));
	}

	Renderer::~Renderer()
	{
		if (m_pRenderTargetView) m_pRenderTargetView->Release();
		if (m_pRenderTargetBuffer) m_pRenderTargetBuffer->Release();
		if (m_pDepthStencilView) m_pDepthStencilView->Release();
		if (m_pDepthStencilBuffer) m_pDepthStencilBuffer->Release();
		if (m_pSwapChain) m_pSwapChain->Release();
		if (m_pDeviceContext)
		{
			m_pDeviceContext->ClearState();
			m_pDeviceContext->Flush();
			m_pDeviceContext->Release();
		}
		if (m_pDevice) m_pDevice->Release();
		if (m_pDxgiFactory) m_pDxgiFactory->Release();

		for(Mesh* m : m_pMeshes)
		{
			delete m;
			m = nullptr;
		}

		if (m_pVehicleTextures.diffuse_texture)
		{
			delete m_pVehicleTextures.diffuse_texture;
			m_pVehicleTextures.diffuse_texture = nullptr;
		}
		if (m_pVehicleTextures.specular_map)
		{
			delete m_pVehicleTextures.specular_map;
			m_pVehicleTextures.specular_map = nullptr;
		}
		if (m_pVehicleTextures.glossiness_map)
		{
			delete m_pVehicleTextures.glossiness_map;
			m_pVehicleTextures.glossiness_map = nullptr;
		}
		if (m_pVehicleTextures.normal_map)
		{
			delete m_pVehicleTextures.normal_map;
			m_pVehicleTextures.normal_map = nullptr;
		}
		if (m_pFireTextures.diffuse_texture)
		{
			delete m_pFireTextures.diffuse_texture;
			m_pFireTextures.diffuse_texture = nullptr;
		}
	}

	void Renderer::Update(const Timer* pTimer)
	{
		m_pCamera->Update(pTimer);

		if(m_DoRotation)
		{
			for (auto mesh : m_pMeshes)
			{
				constexpr float yawAngle = 45.f * TO_RADIANS;
				mesh->m_TotalRotationAngle += yawAngle * pTimer->GetElapsed();
				const Matrix rotationTransform = Matrix::CreateRotationY(mesh->m_TotalRotationAngle);
				const Matrix scaleTransform = Matrix::CreateScale({ 1.f, 1.f, 1.f });
				const Matrix translationTransform = Matrix::CreateTranslation({ 0.f, 0.f, 0.f });
				mesh->worldMatrix = { scaleTransform * rotationTransform * translationTransform };
			}
		}
	}


	void Renderer::Render() const
	{
		if (!m_IsInitialized)
			return;

		constexpr float colour[4] = { .39f, .59f, .93f, 1.f };
		m_pDeviceContext->ClearRenderTargetView(m_pRenderTargetView, colour);
		m_pDeviceContext->ClearDepthStencilView(m_pDepthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);

		// 2. SET PIPELINE + INVOKE DRAW CALLS (= RENDER)
		m_pMeshes[0]->Render(m_pDeviceContext);
		if (m_RenderFire)
			m_pMeshes[1]->Render(m_pDeviceContext);

		// 3. PRESENT BACKBUFFER (SWAP)
		m_pSwapChain->Present(0, 0);
	}

	void Renderer::CycleFilterTechnique()
	{
		for (Mesh* m : m_pMeshes)
		{
			if (static_cast<int>(m_FilterTechnique) < 2)
			{
				m_FilterTechnique = static_cast<FilteringTechnique>(++m_FilteringTechniqueInt);
				m->SetTechnique(m_FilterTechnique);

			}
			else
			{
				m_FilteringTechniqueInt = 0;
				m_FilterTechnique = static_cast<FilteringTechnique>(m_FilteringTechniqueInt);
				m->SetTechnique(m_FilterTechnique);
			}
		}

		switch (m_FilterTechnique)
		{
		case FilteringTechnique::Point:
			std::wcout << L"Filtering technique is now: MIN_MAG_MIP_POINT" << std::endl;
			break;
		case FilteringTechnique::Linear:
			std::wcout << L"Filtering technique is now: MIN_MAG_MIP_LINEAR" << std::endl;
			break;
		case FilteringTechnique::Anisotropic:
			std::wcout << L"Filtering technique is now: ANISOTROPIC" << std::endl;
			break;
		}
	}

	void Renderer::CycleRenderMode()
	{
		if (static_cast<int>(m_RenderMode) < 3)
		{
			m_RenderMode = static_cast<RenderMode>(++m_RenderModeInt);
			m_pVehicleEffect->SetRenderMode(m_RenderModeInt);
		}
		else
		{
			m_RenderModeInt = 0;
			m_RenderMode = static_cast<RenderMode>(m_RenderModeInt);
			m_pVehicleEffect->SetRenderMode(m_RenderModeInt);
		}

		switch (m_RenderMode)
		{
		case RenderMode::Combined:
			std::wcout << L"Render mode is now: Combined" << std::endl;
			break;
		case RenderMode::Lambert:
			std::wcout << L"Render mode is now: Lambert" << std::endl;
			break;
		case RenderMode::Phong:
			std::wcout << L"Render mode is now: Phong" << std::endl;
			break;
		case RenderMode::LambertCosLaw:
			std::wcout << L"Render mode is now: Exposed Area" << std::endl;
			break;
		}
	}

	void Renderer::ToggleRotation() 
	{
		m_DoRotation = !m_DoRotation;
		std::wstring truthString{ m_DoRotation ? L"On" : L"Off" };
		std::wcout << L"Rotation toggled: " << truthString << std::endl;
	}

	void Renderer::ToggleRenderFire() 
	{
		m_RenderFire = !m_RenderFire;
		std::wstring truthString{ m_RenderFire ? L"On" : L"Off" };
		std::wcout << L"FireFX toggled: " << truthString << std::endl;
	}

	HRESULT Renderer::InitializeDirectX()
	{
		//Initialize DirectX pipeline
		//1. Create Device & Context
		//=====
		D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_1;
		uint32_t createDeviceFlags = 0;

#if defined(DEBUG) || defined(_DEBUG)
		createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

		HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, 0, createDeviceFlags, &featureLevel,
			1, D3D11_SDK_VERSION, &m_pDevice, nullptr, &m_pDeviceContext);

		if (FAILED(result))
			return result;

		//Create DXGI Factory
		result = CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&m_pDxgiFactory));
		if (FAILED(result))
			return result;

		//2. Create Swapchain
		//=====
		DXGI_SWAP_CHAIN_DESC swapChainDesc{};
		swapChainDesc.BufferDesc.Width = m_Width;
		swapChainDesc.BufferDesc.Height = m_Height;
		swapChainDesc.BufferDesc.RefreshRate.Numerator = 1;
		swapChainDesc.BufferDesc.RefreshRate.Denominator = 60;
		swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		swapChainDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
		swapChainDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		swapChainDesc.SampleDesc.Count = 1;
		swapChainDesc.SampleDesc.Quality = 0;
		swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		swapChainDesc.BufferCount = 1;
		swapChainDesc.Windowed = true;
		swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
		swapChainDesc.Flags = 0;

		//Get the handle (HWND) from the SDL backbuffer
		SDL_SysWMinfo sysWMInfo{};
		SDL_GetVersion(&sysWMInfo.version);
		SDL_GetWindowWMInfo(m_pWindow, &sysWMInfo);
		swapChainDesc.OutputWindow = sysWMInfo.info.win.window;

		//Create Swapchain
		result = m_pDxgiFactory->CreateSwapChain(m_pDevice, &swapChainDesc, &m_pSwapChain);
		if (FAILED(result))
			return result;

		//3. Create DepthStencil (DS) & DepthStencilView (DSV)
		//Resource
		D3D11_TEXTURE2D_DESC depthStencilDesc{};
		depthStencilDesc.Width = m_Width;
		depthStencilDesc.Height = m_Height;
		depthStencilDesc.MipLevels = 1;
		depthStencilDesc.ArraySize = 1;
		depthStencilDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthStencilDesc.SampleDesc.Count = 1;
		depthStencilDesc.SampleDesc.Quality = 0;
		depthStencilDesc.Usage = D3D11_USAGE_DEFAULT;
		depthStencilDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		depthStencilDesc.CPUAccessFlags = 0;
		depthStencilDesc.MiscFlags = 0;

		//View
		D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc{};
		depthStencilViewDesc.Format = depthStencilDesc.Format;
		depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		depthStencilViewDesc.Texture2D.MipSlice = 0;

		result = m_pDevice->CreateTexture2D(&depthStencilDesc, nullptr, &m_pDepthStencilBuffer);
		if (FAILED(result))
			return result;

		result = m_pDevice->CreateDepthStencilView(m_pDepthStencilBuffer, &depthStencilViewDesc, &m_pDepthStencilView);
		if (FAILED(result))
			return result;

		//4. Create RenderTarget (RT) & RenderTargetView (RTV)
		//=====

		//Resource
		result = m_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&m_pRenderTargetBuffer));
		if (FAILED(result))
			return result;

		result = m_pDevice->CreateRenderTargetView(m_pRenderTargetBuffer, nullptr, &m_pRenderTargetView);
		if (FAILED(result))
			return result;

		//5. Bind RTV & DSV to Output Merger Stage
		//=====
		m_pDeviceContext->OMSetRenderTargets(1, &m_pRenderTargetView, m_pDepthStencilView);

		//6. Set ViewPort
		//=====
		D3D11_VIEWPORT viewport{};
		viewport.Width = static_cast<float>(m_Width);
		viewport.Height = static_cast<float>(m_Height);
		viewport.TopLeftX = 0.f;
		viewport.TopLeftY = 0.f;
		viewport.MinDepth = .0f;
		viewport.MaxDepth = 1.f;
		m_pDeviceContext->RSSetViewports(1, &viewport);

		return result;
	}
}