#pragma once
struct SDL_Window;
struct SDL_Surface;

namespace dae
{
	struct Mesh;
	struct Vertex;

	class Renderer final
	{
	public:
		Renderer(SDL_Window* pWindow);
		~Renderer();

		Renderer(const Renderer&) = delete;
		Renderer(Renderer&&) noexcept = delete;
		Renderer& operator=(const Renderer&) = delete;
		Renderer& operator=(Renderer&&) noexcept = delete;

		void Update(const Timer* pTimer);
		void Render() const;

		void CycleRenderingMode();

		void ToggleRotation() { 
			m_DoRotation = !m_DoRotation; 
		std::cout << "Rotation toggled: " << m_DoRotation << std::endl; }

		void ToggleRenderFire() { 
			m_RenderFire = !m_RenderFire; 
		std::cout << "Fire toggled: " << m_RenderFire << std::endl; }

	private:
		SDL_Window* m_pWindow{};

		int m_Width{};
		int m_Height{};

		std::unique_ptr<Camera> m_pCamera{};

		bool m_IsInitialized{ false };
		ID3D11Device* m_pDevice{};
		ID3D11DeviceContext* m_pDeviceContext{ nullptr };
		IDXGISwapChain* m_pSwapChain{ nullptr };
		ID3D11Texture2D* m_pDepthStencilBuffer{ nullptr };
		ID3D11DepthStencilView* m_pDepthStencilView{ nullptr };
		ID3D11Resource* m_pRenderTargetBuffer{ nullptr };
		ID3D11RenderTargetView* m_pRenderTargetView{ nullptr };
		IDXGIFactory1* m_pDxgiFactory{ nullptr };

		std::vector<Mesh*> m_pMeshes{};

		std::shared_ptr<FireEffect> m_pFireEffect{};
		std::shared_ptr<VehicleEffect> m_pVehicleEffect{};

		TextureStruct m_pVehicleTextures{};
		TextureStruct m_pFireTextures{};

		RenderingTechnique m_RenderingTechnique{ RenderingTechnique::Point };
		int m_RenderingTechniqueInt{};
		bool m_DoRotation{ true };
		bool m_RenderFire{ true };
		//DIRECTX
		HRESULT InitializeDirectX();
		//...
	};
}
