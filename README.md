# Direct3D 11 첫걸음: 빈 창에서 텍스처까지

인프런 무료 강의 [「Direct3D 11 첫걸음: 빈 창에서 텍스처까지」](https://inf.run/Dtko9)의 실습 코드 저장소입니다.

작은 `Renderer` 클래스 하나로 Direct3D 11이 화면에 그림을 그리는 순서를 처음부터 끝까지 따라갑니다. 빈 창에서 시작해 컬러 삼각형과 사각형을 거쳐, 이미지를 입힌 텍스처 사각형까지 만듭니다.

## 수업별 브랜치

각 브랜치에는 **그 수업을 마친 시점의 코드**가 들어 있습니다. 실습하다 막히면 해당 수업의 브랜치와 비교해 보세요.

| 수업 | 주제 | 결과 화면 | 브랜치 |
| --- | --- | --- | --- |
| 0강 | 오리엔테이션 | (코드 없음) | [`00_Orientation`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/00_Orientation) |
| 1강 | 프로젝트 만들기와 Win32 창 띄우기 | 빈 창 | [`01_Window`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/01_Window) |
| 2강 | Device, Context, SwapChain 만들기 | 오류 없이 실행 | [`02_Device`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/02_Device) |
| 3강 | 화면 지우기와 Present | 색이 바뀌는 창 | [`03_Clear`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/03_Clear) |
| 4강 | 첫 삼각형: 정점 버퍼와 셰이더 | 컬러 삼각형 | [`04_FirstTriangle`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/04_FirstTriangle) |
| 5강 | 정점 순서와 컬링 | 사라지는 삼각형, 와이어프레임 | [`05_RasterizerState`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/05_RasterizerState) |
| 6강 | 인덱스 버퍼로 사각형 만들기 | 컬러 사각형 | [`06_IndexBuffer`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/06_IndexBuffer) |
| 7강 | 이미지 입히기: 텍스처, UV, 샘플러 | 텍스처 사각형 | [`07_Texture`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/07_Texture) |
| 8강 | 정리와 다음 단계 | (7강 코드와 같음) | [`07_Texture`](https://github.com/hamtol2/Online_Direct3D11FirstSteps/tree/07_Texture) |

## 실습 환경

- Windows 10/11
- Visual Studio 2026 (**C++를 사용한 데스크톱 개발** 워크로드)
- Windows SDK (Visual Studio를 설치할 때 함께 설치됩니다)

예전 DirectX SDK(June 2010)는 설치하지 않아도 됩니다. Direct3D 11 헤더와 라이브러리는 Windows SDK에 들어 있습니다.

## 코드 받기

원하는 수업의 브랜치만 받으려면 `-b` 뒤에 브랜치 이름을 적습니다.

```bash
git clone -b 01_Window https://github.com/hamtol2/Online_Direct3D11FirstSteps.git
```

이미 받은 저장소에서 다른 수업으로 이동할 때는 다음과 같이 합니다. 직접 수정한 코드가 있다면 먼저 커밋하거나 따로 복사해 두세요.

```bash
git fetch
git switch 01_Window
```

Git을 쓰지 않는다면 GitHub에서 브랜치를 고른 뒤 **Code → Download ZIP**으로 받을 수 있습니다.

## 실행하기

1강부터는 다음 순서로 실행합니다.

1. `D3D11FirstSteps.slnx`를 Visual Studio로 엽니다.
2. 구성은 **Debug**, 플랫폼은 **x64**로 선택합니다.
3. `F5`를 눌러 실행합니다. `Esc`를 누르면 종료됩니다.

## 다음 단계

이 강의에서는 텍스처를 입힌 사각형까지 만듭니다. 행렬과 카메라, 메시와 머티리얼 구조, 깊이 버퍼, 조명과 그림자까지 이어서 만들어 보고 싶다면 다음 강의를 참고하세요.

- [C++ 3D 게임 엔진 만들기 Part 1](https://inf.run/sSpKf)

## 질문

강의 내용에 대한 질문은 인프런 강의의 질문 게시판에 남겨 주세요. 수업 번호, 오류 메시지 전문, 문제가 생긴 코드를 함께 적어 주시면 더 빠르게 도와드릴 수 있습니다.
