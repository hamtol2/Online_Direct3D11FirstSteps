#pragma once

#include "Vector.h"
#include <Windows.h>
#include <d3d11.h>
#include <cstdint>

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
};

class Renderer
{
public:
	Renderer(HWND window, uint32_t width, uint32_t height);
	~Renderer();

	// 화면에 그리기를 처리하는 함수.
	void Render();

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

private:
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

	// 정점 셰이더.
	ID3D11VertexShader* vertexShader = nullptr;

	// 픽셀 셰이더.
	ID3D11PixelShader* pixelShader = nullptr;

	// 입력 레이아웃: 정점 데이터를 설명.
	ID3D11InputLayout* inputLayout = nullptr;
};
