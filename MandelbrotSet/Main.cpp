#include "wtaPoint.hpp"

constexpr auto MARGIN(20l);
constexpr auto ITER(100u);

LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);

void DrawMandelbrot(HDC hdc, const RECT& rc)
{
	const wta::iPoint_t LeftTop(rc.left, rc.top);
	const wta::iPoint_t RightBottom(rc.right, rc.bottom);
	const auto dimensions(RightBottom - LeftTop);
	const auto draw(dimensions - 2 * MARGIN);
	const auto size(draw.min());
	auto ioffset(dimensions - size);
	ioffset /= 2;
	const auto scale(3. / size);
	const wta::Point_t offset(-2., -1.5);

	for(LONG py{}; py < size; ++py)
	{
		for(LONG px{}; px < size; ++px)
		{
			const wta::iPoint_t pa(px, py);
			const wta::Point_t fpa(pa);
			const auto pb(fpa * scale);
			const auto pc(offset + pb);
			UINT iteration{};
			wta::Point_t pt;
			wta::Point_t ps;

			while(ps.sum() <= 4. && iteration < ITER)
			{
				const auto x(ps.sub() + pc.getx());
				pt.sety(2 * pt.mul() + pc.gety());
				pt.setx(x);
				ps = pt.square();
				++iteration;
			}

			if(iteration == ITER)
			{
				const auto pd(ioffset + pa);
				SetPixel(hdc, pd.getx(), pd.gety(), wta::WHITE);
			}
		}
	}
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"MandelbrotClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Mandelbrot Set", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};

	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		DrawMandelbrot(hdc, rc);

		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		ret = DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return ret;
}
