#include "Renderer.h"
#include <stdexcept>
#include <cmath>
#include <d3dcompiler.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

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

	// 텍스처 생성.
	CreateTexture("Assets/Texture.png");

	// 샘플러 생성.
	CreateSampler();

	// 전역 접근 객체 설정.
	instance = this;
}

Renderer::~Renderer()
{
	instance = nullptr;

	// 리소스 해제.
	SafeRelease(textureView);
	SafeRelease(samplerState);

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

	// 셰이더 리소스/샘플러 설정.
	context->PSSetShaderResources(0, 1, &textureView);
	context->PSSetSamplers(0, 1, &samplerState);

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

void Renderer::ToggleFilter()
{
	usePointFilter = !usePointFilter;
	CreateSampler();
}

void Renderer::ToggleAddressMode()
{
	useClampAddress = !useClampAddress;
	CreateSampler();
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

		{ Vector3(-0.5f, 0.5f, 0.0f), Color(1.0f, 0.0f, 0.0f), Vector2(0.0f, 0.0f) },
		{ Vector3(0.5f, 0.5f, 0.0f), Color(0.0f, 1.0f, 0.0f), Vector2(2.0f, 0.0f) },
		{ Vector3(0.5f, -0.5f, 0.0f), Color(0.0f, 0.0f, 1.0f), Vector2(2.0f, 2.0f) },
		{ Vector3(-0.5f, -0.5f, 0.0f), Color(1.0f, 1.0f, 0.0f), Vector2(0.0f, 2.0f) },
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

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0 },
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

void Renderer::CreateTexture(const std::string& path)
{
	int imageWidth = 0;
	int imageHeight = 0;
	int imageChannels = 0;

	// stb 라이브러리를 활용해 이미지 로드.
	stbi_uc* pixels = stbi_load(
		path.c_str(),
		&imageWidth,
		&imageHeight,
		&imageChannels,
		4
	);

	// 로드 실패 확인.
	if (pixels == nullptr)
	{
		MessageBoxA(nullptr, stbi_failure_reason(), "이미지 로드 실패", MB_OK);
		throw std::runtime_error("이미지 로드 실패");
	}

	// GPU 텍스처 생성.

	// Texture2D 텍스처 생성 -> ShaderResourceView 생성.

	/*
	* UINT Width;
      UINT Height;
      UINT MipLevels;
      UINT ArraySize;
      DXGI_FORMAT Format;
      DXGI_SAMPLE_DESC SampleDesc;
      D3D11_USAGE Usage;
      UINT BindFlags;
      UINT CPUAccessFlags;
      UINT MiscFlags;
	*/

	D3D11_TEXTURE2D_DESC desc = {};
	desc.Width = static_cast<uint32_t>(imageWidth);
	desc.Height = static_cast<uint32_t>(imageHeight);
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA data = {};
	data.pSysMem = pixels;
	data.SysMemPitch = static_cast<uint32_t>(imageWidth * 4);

	ID3D11Texture2D* texture = nullptr;
	HRESULT result = device->CreateTexture2D(&desc, &data, &texture);

	// 리소스 해제.
	stbi_image_free(pixels);

	ThrowIfFailed(result, L"텍스처 생성 실패");

	result = device->CreateShaderResourceView(texture, nullptr, &textureView);

	// 리소스 해제.
	SafeRelease(texture);

	ThrowIfFailed(result, L"셰이더 리소스 뷰 생성 실패");
}

void Renderer::CreateSampler()
{
	/*
	* D3D11_FILTER Filter;
      D3D11_TEXTURE_ADDRESS_MODE AddressU;
      D3D11_TEXTURE_ADDRESS_MODE AddressV;
      D3D11_TEXTURE_ADDRESS_MODE AddressW;
      FLOAT MipLODBias;
      UINT MaxAnisotropy;
      D3D11_COMPARISON_FUNC ComparisonFunc;
      FLOAT BorderColor[ 4 ];
      FLOAT MinLOD;
      FLOAT MaxLOD;
	* 
	*/

	D3D11_FILTER filter
		= usePointFilter ? D3D11_FILTER_MIN_MAG_MIP_POINT : D3D11_FILTER_MIN_MAG_MIP_LINEAR;

	D3D11_TEXTURE_ADDRESS_MODE address
		= useClampAddress ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;

	D3D11_SAMPLER_DESC desc = {};
	desc.Filter = filter;
	desc.AddressU = address;
	desc.AddressV = address;
	desc.AddressW = address;
	desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	desc.MaxLOD = D3D11_FLOAT32_MAX;

	// 이전 샘플러가 있다면 해제.
	if (samplerState != nullptr)
	{
		SafeRelease(samplerState);
	}

	HRESULT result = device->CreateSamplerState(&desc, &samplerState);
	ThrowIfFailed(result, L"샘플러 스테이트 생성 실패");
}
