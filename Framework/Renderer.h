#pragma once

#include "Vector.h"
#include <Windows.h>
#include <d3d11.h>
#include <cstdint>
#include <string>

// D3D11 리소스 해제할 때 사용할 함수.
template<typename T>
void SafeRelease(T*& object)
{
	if (object)
	{
		object->Release();
		object = nullptr;
	}
}

// 정점 구조체.
struct Vertex
{
	Vector3 position;
	Color color;
	Vector2 uv;
};

// 래스터 모드.
enum class RasterMode
{
	CullBack,
	CullNone,
	WireFrame
};

class Renderer
{
public:
	Renderer(HWND window, uint32_t width, uint32_t height);
	~Renderer();

	// 화면에 그리기를 처리하는 함수.
	void Render();

	// 래스터라이저 모드 설정 함수.
	void SetRasterMode(RasterMode mode);

	// 필터 모드 토글 함수.
	void ToggleFilter();

	// 어드레스 모드 토글 함수.
	void ToggleAddressMode();

	// 렌더러 객체 유효성 확인 함수.
	static bool IsValid();

	// 전역 접근 함수.
	static Renderer& Get();

	Renderer(const Renderer&) = delete;
	Renderer& operator=(const Renderer&) = delete;

private:
	// 장치 생성 처리 함수.
	void CreateDeviceAndSwapChain(HWND window);

	// 렌더 타겟 뷰 생성 함수.
	void CreateRenderTargetView();

	// 삼각형 모양 및 정점 버퍼 생성 함수.
	void CreateGeometry();

	// 셰이더 생성 함수.
	void CreateShaders();

	// 래스터라이저 스테이트 생성 함수.
	void CreateRasterizerStates();

	// 텍스처 생성 함수.
	void CreateTexture(const std::string& path);

	// 샘플러 생성 함수.
	void CreateSampler();

private:

	// 전역 접근이 가능하도록 변수 추가.
	inline static Renderer* instance = nullptr;

	// 프레임 크기.
	uint32_t width = 0;
	uint32_t height = 0;

	// 장치.
	ID3D11Device* device = nullptr;
	ID3D11DeviceContext* context = nullptr;
	IDXGISwapChain* swapChain = nullptr;

	// 리소스.
	ID3D11RenderTargetView* renderTargetView = nullptr;

	// 정점 버퍼: 정점 데이터를 담아서 그래픽스 파이프라인에 전달.
	ID3D11Buffer* vertexBuffer = nullptr;

	// 인덱스 버퍼: 정점을 이어서 삼각형을 구성하는 순서를 전달.
	ID3D11Buffer* indexBuffer = nullptr;

	// 인덱스 수.
	uint32_t indexCount = 0;

	// 정점 셰이더.
	ID3D11VertexShader* vertexShader = nullptr;

	// 픽셀 셰이더.
	ID3D11PixelShader* pixelShader = nullptr;

	// 입력 레이아웃: 정점 데이터를 설명.
	ID3D11InputLayout* inputLayout = nullptr;

	ID3D11RasterizerState* cullBackState = nullptr;
	ID3D11RasterizerState* cullNoneState = nullptr;
	ID3D11RasterizerState* wireFrameState = nullptr;

	RasterMode rasterMode = RasterMode::CullBack;

	// 텍스처 관련 변수.
	ID3D11ShaderResourceView* textureView = nullptr;
	ID3D11SamplerState* samplerState = nullptr;

	bool usePointFilter = false;
	bool useClampAddress = false;
};
