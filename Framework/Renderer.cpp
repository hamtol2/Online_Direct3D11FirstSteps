#include "Renderer.h"
#include <stdexcept>

// 처리 실패 시 예외를 발생시키는 매크로 함수.
#define ThrowIfFailed(result, message)							\
	do															\
	{															\
		if (FAILED(result))										\
		{														\
			MessageBoxW(nullptr, message, L"D3D Error", MB_OK);	\
			throw std::runtime_error("D3D11 call failed");		\
		}														\
	} while (false)

Renderer::Renderer(HWND window, uint32_t width, uint32_t height)
	: width(width), height(height)
{
	// 장치 생성.
	CreateDeviceAndSwapChain(window);
}

Renderer::~Renderer()
{
	// 리소스 해제.
	SafeRelease(swapChain);
	SafeRelease(context);
	SafeRelease(device);
}

void Renderer::CreateDeviceAndSwapChain(HWND window)
{
	uint32_t flag = 0;
#if defined(_DEBUG)
	flag |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	D3D_FEATURE_LEVEL featureLevels[] =
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0
	};

	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferDesc.Width = width;
	swapChainDesc.BufferDesc.Height = height;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.Windowed = true;
	swapChainDesc.OutputWindow = window;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	D3D_FEATURE_LEVEL createdLevel = {};
	HRESULT result = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		flag,
		featureLevels,
		_countof(featureLevels),
		D3D11_SDK_VERSION,
		&swapChainDesc,
		&swapChain,
		&device,
		&createdLevel,
		&context
	);

	// 오류 확인.
	ThrowIfFailed(result, L"장치와 스왑 체인 생성 실패");
}
