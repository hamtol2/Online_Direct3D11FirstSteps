#include "Renderer.h"
#include <stdexcept>
#include <cmath>
#include <d3dcompiler.h>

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

	// 정점 버퍼 생성.
	CreateGeometry();

	// 셰이더 생성.
	CreateShaders();

	// 래스터 라이저 스테이트 생성.
	CreateRasterizerStates();

	// 전역 접근 객체 설정.
	instance = this;
}

Renderer::~Renderer()
{
	instance = nullptr;

	// 리소스 해제.
	SafeRelease(cullBackState);
	SafeRelease(cullNoneState);
	SafeRelease(wireFrameState);

	SafeRelease(inputLayout);
	SafeRelease(pixelShader);
	SafeRelease(indexBuffer);
	SafeRelease(vertexShader);
	SafeRelease(vertexBuffer);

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
	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = static_cast<float>(width);
	viewport.Height = static_cast<float>(height);
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	context->RSSetViewports(1, &viewport);

	uint32_t stride = sizeof(Vertex);
	uint32_t offset = 0;
	context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	context->IASetInputLayout(inputLayout);
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// 래스터라이저 스테이트 설정.
	switch (rasterMode)
	{
	case RasterMode::CullBack:
		context->RSSetState(cullBackState);
		break;

	case RasterMode::CullNone:
		context->RSSetState(cullNoneState);
		break;

	case RasterMode::WireFrame:
		context->RSSetState(wireFrameState);
		break;
	}

	// 셰이더 설정.
	context->VSSetShader(vertexShader, nullptr, 0);
	context->PSSetShader(pixelShader, nullptr, 0);

	// 드로우 콜(Draw).
	//context->Draw(3, 0);
	context->DrawIndexed(indexCount, 0, 0);

	// 3. 버퍼 교환(Present).
	swapChain->Present(1, 0);
}

void Renderer::SetRasterMode(RasterMode mode)
{
	rasterMode = mode;
}

bool Renderer::IsValid()
{
	return instance != nullptr;
}

Renderer& Renderer::Get()
{
	return *instance;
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

void Renderer::CreateGeometry()
{
	// 삼각형을 이루는 정점 배열 (데이터).
	Vertex vertices[] =
	{
		//{ Vector3(0.0f, 0.5f, 0.0f), Color(1.0f, 0.0f, 0.0f) },
		//{ Vector3(0.5f, -0.5f, 0.0f), Color(0.0f, 1.0f, 0.0f) },
		//{ Vector3(-0.5f, -0.5f, 0.0f), Color(0.0f, 0.0f, 1.0f) },

		{ Vector3(-0.5f, 0.5f, 0.0f), Color(1.0f, 0.0f, 0.0f) },
		{ Vector3(0.5f, 0.5f, 0.0f), Color(0.0f, 1.0f, 0.0f) },
		{ Vector3(0.5f, -0.5f, 0.0f), Color(0.0f, 0.0f, 1.0f) },
		{ Vector3(-0.5f, -0.5f, 0.0f), Color(1.0f, 1.0f, 0.0f) },
	};

	D3D11_BUFFER_DESC vertexDesc = {};
	vertexDesc.ByteWidth = sizeof(Vertex) * _countof(vertices);
	vertexDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA vertexData = {};
	vertexData.pSysMem = vertices;

	// 정점 버퍼 생성.
	HRESULT result = device->CreateBuffer(&vertexDesc, &vertexData, &vertexBuffer);
	ThrowIfFailed(result, L"정점 버퍼 생성 실패");

	// 인덱스 배열.
	uint32_t indices[] = { 0, 1, 2, 0, 2, 3 };

	// 인덱스 수 설정.
	indexCount = _countof(indices);

	// 인덱스 버퍼 설정 구조체.
	D3D11_BUFFER_DESC indexDesc = {};
	indexDesc.ByteWidth = sizeof(uint32_t) * _countof(indices);
	indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	indexDesc.Usage = D3D11_USAGE_DEFAULT;

	D3D11_SUBRESOURCE_DATA indexData = {};
	indexData.pSysMem = indices;

	// 인덱스 버퍼 생성.
	result = device->CreateBuffer(&indexDesc, &indexData, &indexBuffer);

	ThrowIfFailed(result, L"인덱스 버퍼 생성 실패");
}

void Renderer::CreateShaders()
{
	// 컴파일된 셰이더 객체(CSO) 로드.
	ID3DBlob* vertexShaderBuffer = nullptr;
	HRESULT result = D3DReadFileToBlob(L"DefaultVS.cso", &vertexShaderBuffer);
	ThrowIfFailed(result, L"정점 셰이더 파일을 찾을 수 없습니다.");

	// 정점 셰이더 객체 생성.
	result = device->CreateVertexShader(
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		nullptr,
		&vertexShader
	);

	ThrowIfFailed(result, L"정점 셰이더 객체 생성 실패");


	ID3DBlob* pixelShaderBuffer = nullptr;
	result = D3DReadFileToBlob(L"DefaultPS.cso", &pixelShaderBuffer);
	ThrowIfFailed(result, L"픽셀 셰이더 파일을 찾을 수 없습니다.");

	// 픽셀 셰이더 객체 생성.
	result = device->CreatePixelShader(
		pixelShaderBuffer->GetBufferPointer(),
		pixelShaderBuffer->GetBufferSize(),
		nullptr,
		&pixelShader
	);

	ThrowIfFailed(result, L"픽셀 셰이더 객체 생성 실패");

	/*
	* LPCSTR SemanticName;
	  UINT SemanticIndex;
	  DXGI_FORMAT Format;
	  UINT InputSlot;
	  UINT AlignedByteOffset;
	  D3D11_INPUT_CLASSIFICATION InputSlotClass;
	  UINT InstanceDataStepRate;
	*
	*/

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	// 입력 레이아웃 객체 생성.
	result = device->CreateInputLayout(
		layout,
		_countof(layout),
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		&inputLayout
	);

	// 사용한 리소스 해제.
	SafeRelease(vertexShaderBuffer);
	SafeRelease(pixelShaderBuffer);

	ThrowIfFailed(result, L"입력 레이아웃 생성 실패");
}

void Renderer::CreateRasterizerStates()
{
	D3D11_RASTERIZER_DESC desc = {};
	desc.FillMode = D3D11_FILL_SOLID;
	desc.CullMode = D3D11_CULL_BACK;
	desc.FrontCounterClockwise = false;
	desc.DepthClipEnable = true;

	HRESULT result = device->CreateRasterizerState(&desc, &cullBackState);
	ThrowIfFailed(result, L"래스터라이저 스테이트(기본) 생성 실패");

	desc.CullMode = D3D11_CULL_NONE;
	result = device->CreateRasterizerState(&desc, &cullNoneState);
	ThrowIfFailed(result, L"래스터라이저 스테이트(컬링 끔) 생성 실패");

	desc.FillMode = D3D11_FILL_WIREFRAME;
	result = device->CreateRasterizerState(&desc, &wireFrameState);
	ThrowIfFailed(result, L"래스터라이저 스테이트(와이어 프레임) 생성 실패");
}
