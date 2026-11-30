# 2026_21 WinAPI Framework

Windows 데스크톱용 2D 게임 프레임워크. Win32 창 하나에서 GDI로 그리고, 씬·오브젝트·컴포넌트·고정 타임스텝 물리·충돌·스프라이트 애니메이션·FMOD 사운드를 얹는 구조다. 현재 샘플은 타이틀에서 엔터로 들어가는 횡스크롤 스타일 스테이지(플레이어, 탄, 포메이션 적)다.

## 스택

| 항목 | 내용 |
| --- | --- |
| 언어 | C++20 (`stdcpp20`) |
| IDE / 툴셋 | Visual Studio 2022, Platform Toolset v143 |
| 타깃 | Windows 10 SDK (`10.0`), Unicode, 서브시스템 Windows (`wWinMain`) |
| 구성 | Debug / Release × Win32, x64. 프리컴파일 헤더·FMOD include/lib는 **x64**에만 걸려 있다 |
| 그래픽 | Win32 GDI. 백버퍼 `CreateCompatibleDC` + `StretchBlt` (논리 해상도 × `SCALE`) |
| 보조 라이브러리 | `winmm.lib`, `Msimg32.lib` (타이머, `AlphaBlend` / `TransparentBlt`) |
| 사운드 | FMOD (`Library/Fmod`, 링크 `fmod_vc.lib`, 채널 32, BGM/SFX 채널 그룹) |
| 표준 라이브러리 | `vector`, `unordered_map`, `unique_ptr`, `filesystem`, `function`, `format`, `numbers`, concepts |
| 메모리 점검 | Debug에서 `_CrtSetDbgFlag` 누수 체크, `new`를 `_NORMAL_BLOCK`으로 재정의 |

외부 엔진(Unity, DirectX, SDL)은 쓰지 않는다. 렌더와 입력은 Win32 API, 수학은 자체 `Vec2`다.

## 디렉터리

```
2026_21_winapi_framework(배포용)/
├── 2026_21_winapi_framework.sln
├── 2026_21_winapi_framework/     소스, vcxproj, .rc
├── Library/Fmod/                 inc, lib (fmod_vc.lib, fmodL_vc.lib)
├── Output/
│   ├── build/                    Release exe, Resource/Texture/*.bmp
│   └── build_debug/              Debug exe
└── Intermediate/                 오브젝트, pch
```

리소스 루트는 실행 파일 위치에서 두 단계 위가 아니라, **실행 파일의 부모의 `build/Resource`** 다.

`GetModuleFileName` → `parent_path().parent_path() / L"build" / L"Resource"`

Debug 실행 파일(`Output/build_debug`)도 텍스처는 `Output/build/Resource`를 본다. 등록된 키는 `Player`, `Player_m`, `Player_walk`, `Player_splash` (BMP, 마젠타 계열 마스크).

## 빌드 산출

| 구성 | 출력 |
| --- | --- |
| Debug \| x64 | `Output/build_debug/` |
| Release \| x64 | `Output/build/` |

창 제목은 `2-1 framework`, 윈도우 클래스 이름은 `FrameWork`. 스타일은 `WS_OVERLAPPEDWINDOW`에서 최대화·크기 조절을 뺀 고정 창이고, 화면 중앙에 뜬다.

## 화면 크기

| 상수 | 값 | 의미 |
| --- | --- | --- |
| `TILE` | 32 | 타일 한 칸 |
| `WINDOW_WIDTH` | 640 (`TILE * 20`) | 논리 가로 |
| `WINDOW_HEIGHT` | 360 (16:9) | 논리 세로 |
| `SCALE` | 2 | 클라이언트 영역 1280×720 |
| `FIXED_DT` | 1/60 | 물리 틱 |

그리기는 640×360 백버퍼에 하고, 화면에 2배로 `StretchBlt` 한다. 서브 윈도우(`SUB_WIDTH`, `MAIN_OFFSET`)용 코드는 남아 있으나 생성은 주석 처리되어 있다.

## 실행 흐름

```
wWinMain
  └─ Window::Run
       ├─ RegisterClassEx / CreateWindow / ShowWindow
       ├─ Core::Init
       │    Time, ResourceManager, SceneManager, 백버퍼
       └─ PeekMessage 루프
            메시지 있음 → Translate / Dispatch
            없음       → Core::GameLoop
                 MainUpdate → MainRender
WM_DESTROY → PostQuitMessage → Core::CleanUp
```

`Core::MainUpdate` 순서:

1. `Time::Update`, `Input::Update`
2. 현재 씬 `Update` (가변 델타)
3. 누적 시간이 `FIXED_DT` 이상이면 반복: 씬 `FixedUpdate(1/60)` → `CollisionManager::Update`
4. `SceneManager::Flush` (지연 스폰, 예약된 씬 전환)
5. `SoundManager::Update` (`System::update`)

`MainRender`는 백버퍼를 흰색으로 지운 뒤 씬을 그리고, 메인 DC에 확대 복사한다.

## 레이어

`Layer` 순서가 곧 그리기 순서다. 앞쪽 레이어가 먼저 그려지고, 같은 레이어 안에서는 `zOrder`가 작은 쪽이 먼저다.

`BackGround` → `Default` → `Enemy` → `Player` → `PlayerBullet` → `EnemyBullet` → `Effect`

`GameScene`이 켜 두는 충돌 쌍은 `PlayerBullet`–`Enemy`, `Player`–`Enemy`뿐이다.

## 모듈

소스는 폴더를 나누지 않고 `2026_21_winapi_framework/` 한곳에 있다. 역할만 나누면 아래와 같다.

### 앱 / 루프

| 파일 | 역할 |
| --- | --- |
| `main.cpp` | `wWinMain`. Debug CRT 누수 플래그 후 `Window::Run` |
| `Window` | 클래스 등록, 창 생성, `PeekMessage` 루프, 휠 델타 |
| `Core` | 매니저 수명, 백버퍼·임시 DC·1×1 알파 DC, 업데이트/렌더 |
| `Time` | `QueryPerformanceCounter` 델타, FPS, 타임스케일, 히트스톱. 델타 상한 0.1초 |
| `Input` | `GetAsyncKeyState` 기반 `NONE/DOWN/PRESS/UP`, 마우스, 휠 |

매크로: `GET_SINGLE`, `fDT`, `GET_KEY` / `GET_KEYDOWN` / `GET_KEYUP`, `SAFE_DELETE`. 싱글톤은 Meyer's singleton (`static` 지역 객체)이고 복사·대입을 막는다.

### 씬

| 파일 | 역할 |
| --- | --- |
| `Scene` | 레이어별 `unique_ptr<Object>`. `AddObject`는 보류 목록에 넣고 `Flush`에서 합친다. 죽은 오브젝트는 `RemoveDeadObjects` |
| `SceneManager` | `Title`, `Game` 등록. `LoadScene`은 즉시 바꾸지 않고 `m_nextScene`에 넣어 `Flush`에서 교체 |
| `TitleScene` | Enter → `Game` |
| `GameScene` | 포메이션, 적 5, 플레이어. ESC → `Title`. 페이드 인. `C` 히트스톱 0.1초, `V` 홀드 시 타임스케일 0.5 |

씬 전환 시 충돌 명단을 비우고, 이전 씬 `Release`, `Time::Reset`, 새 씬 `Init` 후 한 번 더 `Flush`한다.

### 오브젝트 / 컴포넌트

`Object`가 위치, 크기, 각도, 레이어, zOrder, active, dead를 가진다. 컴포넌트는 `vector<unique_ptr<Component>>`다.

```cpp
player->AddComponent<Rigidbody>();          // C++20 concept ComponentType
player->GetComponent<Animator>();           // dynamic_cast
```

| 컴포넌트 | 하는 일 |
| --- | --- |
| `Rigidbody` | 힘 → 충격량 → 속도 → 위치. 질량, 바닥 마찰, 공기 저항, 탄성, 중력(기본 980, 기본은 꺼짐), kinematic, 최대 속도, grounded |
| `Collider` | 소유자 중심 + offset, id, trigger, 디버그 표시 토글 |
| `BoxCollider` | 크기. 각도 없으면 AABB, 있으면 OBB |
| `CircleCollider` | 반지름 |
| `Animator` | 이름별 `Animation`, 현재 클립, 좌우 반전 |
| `Animation` | 시트에서 `lt/size/step/count/frameTime`. 루프, 시작·끝·프레임 콜백 |

충돌은 `CollisionManager`가 담당한다. 레이어 마스크로 검사 쌍을 고르고, 접촉 맵으로 Enter / Stay / Exit를 나눈 뒤 `Object` 가상 함수로 넘긴다. 겹침은 슬롭 0.5px, 보정 80%, 느린 충돌(50 미만)은 튕기지 않게 해서 바닥 떨림을 줄인다.

### 콘텐츠 오브젝트

| 타입 | 동작 |
| --- | --- |
| `Player` | 중력 리지드바디, 박스 콜라이더, `Player_walk` 시트(32×32, 6프레임). 발사로 `Bullet` 생성 |
| `Bullet` | 속도 이동. 충돌하거나 화면 밖이면 `Destroy` |
| `Formation` | 좌우로 왕복하는 대형 기준점 |
| `Enemy` | 포메이션 슬롯을 따라감. HP 3, 피격 시 넉백 후 사망 |
| `Splash` | 스플래시 시트 애니 후 제거용 이펙트 오브젝트 |

### 리소스 / 그리기

| 파일 | 역할 |
| --- | --- |
| `Texture` | BMP 로드, DC, 컬러키 마스크, 좌우 반전 DC |
| `ResourceManager` | 텍스처 맵, `BrushType`(Hollow, Pink), `PenType`(Green, Red) |
| `GDISelector` | 펜/브러시/폰트를 선택하고 소멸자에서 원복 (RAII) |
| `Utils` | 사각형·타원·선·텍스트, 텍스처, 회전(`PlgBlt`), 알파 박스, 텍스처 알파 |
| `Vec2` | 길이, 정규화, 내적, 외적, 회전, 각도. 벡터끼리의 `*` `/`는 삭제 |
| `Resource.h` | 게임 리소스 베이스가 아니다. VS 리소스 스크립트 ID (`IDI_…`, 메뉴, 다이얼로그) |

### 사운드

`SoundManager`는 FMOD `System`, 마스터 / BGM / SFX 그룹, 키별 `Sound`와 동시 재생 채널, BGM 중복 재생 방지를 갖고 있다. `Core::MainUpdate`는 `Update()`만 호출한다. **`Init()` / `Release()`는 `Core`에 연결되어 있지 않고**, `RegisterSound`의 `Load`도 주석이다. 사운드 파일을 쓰려면 `Core::Init`에서 `SoundManager::Init`을 호출하고, 리소스 경로 아래 `Sound\`에 파일을 둔 뒤 `RegisterSound`를 채워야 한다.

## C++ 사용 방식

- 소유권은 `std::unique_ptr`. 씬이 오브젝트를, 오브젝트가 컴포넌트를, 매니저가 텍스처·씬을 소유한다. 충돌 매니저·애니메이터의 현재 클립·컴포넌트의 owner는 빌린 포인터다.
- 생성 제한은 concept (`ComponentType`, `ObjectType`, `SceneType`, `Number`)로 건다.
- 씬 추가와 씬 전환은 프레임 끝 `Flush`로 미룬다. 업데이트 도중 컨테이너를 고치지 않기 위해서다.
- 물리와 렌더 델타를 분리한다. 렌더·입력 반응은 `fDT`, 이동·충돌은 1/60 고정 틱이다.
- GDI 오브젝트 선택은 `GDISelector` 스코프로 되돌린다.

## 조작 (샘플)

| 키 | 결과 |
| --- | --- |
| Enter (타이틀) | 게임 씬 |
| Esc (게임) | 타이틀 씬 |
| C | 히트스톱 0.1초 |
| V (홀드) | 게임 시간 0.5배 |

플레이어 이동·점프·발사 키는 `Player::Update`에 있다.

## 손댈 때 보는 곳

| 하고 싶은 일 | 파일 |
| --- | --- |
| 씬 추가 | `Scene` 파생 → `SceneManager::Init`의 `RegisterScene` |
| 적·플레이어 배치 | `GameScene::Init` |
| 충돌 레이어 | `CollisionManager::SetLayerCollision` (씬 `Init`) |
| 그림 추가 | `Output/build/Resource/Texture` + `ResourceManager::RegisterTextures` |
| 프레임 시간 / 슬로모 | `Time`, `Defines.h`의 `FIXED_DT` |
| 창 크기 | `Defines.h`의 `TILE`, `SCALE` |
