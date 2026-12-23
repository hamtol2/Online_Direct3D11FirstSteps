#include "Renderer.h"
#include <stdexcept>
#include <cmath>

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

	// RTV 생성.
	CreateRenderTargetView();
}

Renderer::~Renderer()
{
	// 리소스 해제.
	SafeRelease(renderTargetView);

	SafeRelease(swapChain);
	SafeRelease(context);
	SafeRelease(device);
}

void Renderer::Render()
{
	// 프레임 처리.
	// 0. 사용할 렌더 타겟 설정.
	context->OMSetRenderTargets(1, &renderTargetView, nullptr);

	// 1. 지우기 -> 한가지 색상으로 프레임 색칠하기.
	const float clearColor[4] = { 0.6f, 0.7f, 0.8f, 1.0f };
	//float seconds = static_cast<float>(GetTickCount64()) / 1000.0f;
	//float clearColor[4] =
	//{
	//	0.5f + 0.5f * sinf(seconds),
	//	0.5f + 0.5f * sinf(seconds + 2.0f),
	//	0.5f + 0.5f * sinf(seconds + 4.0f),
	//	1.0f
	//};

	context->ClearRenderTargetView(renderTargetView, clearColor);
	
	// 2. 장면 그리기.
	
	// 3. 버퍼 교환(Present).
	swapChain->Present(1, 0);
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

void Renderer::CreateRenderTargetView()
{
	// 스왑체인으로 부터 프레임 버퍼 가져오기.
	ID3D11Texture2D* backbuffer = nullptr;
	HRESULT result = swapChain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
	ThrowIfFailed(result, L"백버퍼 가져오기 실패");

	// 렌더 타겟 뷰 생성.
	result = device->CreateRenderTargetView(backbuffer, nullptr, &renderTargetView);

	// 사용한 리소스 해제.
	SafeRelease(backbuffer);

	// 생성 여부 확인.
	ThrowIfFailed(result, L"렌더 타겟 뷰 생성 실패");
}
