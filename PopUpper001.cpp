
// PopUpper001.cpp : アプリケーションのエントリ ポイントを定義します。
//

#include "framework.h"
#include "PopUpper001.h"

#define MAX_LOADSTRING 100

#define Label
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4996)

// グローバル変数:
HINSTANCE hInst;                                // 現在のインターフェイス
WCHAR szTitle[MAX_LOADSTRING];                  // タイトル バーのテキスト
WCHAR szWindowClass[MAX_LOADSTRING];            // メイン ウィンドウ クラス名

// このコード モジュールに含まれる関数の宣言を転送します:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

BOOL ReadConfigFile();
BOOL ReadConfigFileTag(WCHAR CfgName[], WCHAR TagName[], WCHAR Buf[], UINT Size);
BOOL TailCutter(WCHAR Buff[], UINT Len);
BOOL ReadMessageFile();
BOOL IsEnableConfig();
BOOL IsEnableCLine();

SIZE WindowSize = { 320, 240 }; 
POINT Offset = { 0, 0 };
WCHAR TitleBarText[256] = L"PopUpper";
WCHAR ContentText[0x100ff*2] = L"Hello, PopUpper!";
SIZE ScreenSize = { 0, 0 };
UINT_PTR TID = -1;
WORD TimeCount = 0;
WORD TimeCountEnd = 100;
UINT ElpasedTime = 250;
BOOL TimerEnable = FALSE;

WCHAR CfgName[1024] = L"Config.cfg";
WCHAR MessName[1024] = L"messages.txt";

BOOL EnableCfg = FALSE;
BOOL EnableCLine = FALSE;

HANDLE TimeoutTimer = NULL;

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: ここにコードを挿入してください。

    // グローバル文字列を初期化する
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_POPUPPER001, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    HDC hScreenDC = GetDC(NULL);
    ScreenSize.cx = GetDeviceCaps(hScreenDC, HORZRES);
    ScreenSize.cy = GetDeviceCaps(hScreenDC, VERTRES);
    ReleaseDC(NULL, hScreenDC);


    IsEnableCLine();
    if (EnableCLine) {

    }
    else {
        IsEnableConfig();
        if (EnableCfg) ReadConfigFile();
        ReadMessageFile();
    }

    // アプリケーション初期化の実行:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_POPUPPER001));

    MSG msg;

    // メイン メッセージ ループ:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

BOOL ReadMessageFile() {
    HANDLE hFile = CreateFileW(MessName, GENERIC_READ, FILE_SHARE_READ,NULL,OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    const UINT Len = 0x100ff;
    DWORD Readed = -1;
    WCHAR Buf[Len+1] = L"\0";

    ReadFile(hFile, Buf, sizeof(Buf), &Readed, NULL);

    WCHAR Buff[Len + 1] = L"\0";
    MultiByteToWideChar(CP_ACP, MB_COMPOSITE, (LPCCH)&Buf, Len, Buff, Len);
    lstrcpy(ContentText, Buff);

    return TRUE;
}

BOOL IsEnableCLine() {
    HANDLE X = CreateFile(CfgName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    CloseHandle(X);

    if (X == NULL) {
        return FALSE;
    }

    const UINT Len = 0xff*0x0f;
    WCHAR BuffA[Len] = L"\0";
    BOOL A = ReadConfigFileTag(CfgName, (WCHAR[])L"GetCommandLine", BuffA, Len);
    TailCutter(BuffA, Len);
    EnableCLine = (lstrcmp( & BuffA[1], L"true") == 0 ? TRUE : FALSE);//grobal.

    return A;
}
BOOL IsEnableConfig() {
    HANDLE X = CreateFile(CfgName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    CloseHandle(X);

    if (X == NULL) {
        return FALSE;
    }

    const UINT Len = 0xff*0x0f;
    WCHAR BuffA[Len] = L"\0";
    BOOL A = ReadConfigFileTag(CfgName, (WCHAR[])L"EnableConfig", BuffA, Len);
    TailCutter(BuffA, Len);
    EnableCfg = (lstrcmp( & BuffA[1], L"true") == 0 ? TRUE : FALSE);//grobal.

    return A;
}

BOOL ReadConfigFile() {
    const UINT Len = 0xff*0x0f;
    WCHAR BuffA[Len] = L"\0";
    WCHAR BuffB[Len] = L"\0";

    HANDLE X = CreateFile(CfgName, GENERIC_READ, FILE_SHARE_READ, NULL,OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    CloseHandle(X);

    if (X == NULL) {
        return FALSE;
    }

    BOOL A = ReadConfigFileTag(CfgName, (WCHAR[])L"Width", BuffA, Len);
    BOOL B = ReadConfigFileTag(CfgName, (WCHAR[])L"Height", BuffB, Len);

    WindowSize.cx = _ttol(&BuffA[1]);//grobal.
    WindowSize.cy = _ttol(&BuffB[1]);//grobal.
    WCHAR BuffC[Len] = L"\0";
    BOOL C = ReadConfigFileTag(CfgName, (WCHAR[])L"TitleBar", BuffC, Len);
    TailCutter(BuffC, Len);
    lstrcpy(TitleBarText, &BuffC[1]);//grobal.

    WCHAR BuffD[Len] = L"\0";
    BOOL D = ReadConfigFileTag(CfgName, (WCHAR[])L"TimerINTERVAL", BuffD, Len);
    ElpasedTime = _ttol(&BuffD[1]);//grobal.

    WCHAR BuffE[Len] = L"\0";
    BOOL E = ReadConfigFileTag(CfgName, (WCHAR[])L"TimerDropCount", BuffE, Len);
    TimeCountEnd = _ttol(&BuffE[1]);//grobal.

    WCHAR BuffF[Len] = L"\0";
    BOOL F = ReadConfigFileTag(CfgName, (WCHAR[])L"TimerEnable", BuffF, Len);
    TimerEnable = (lstrcmp(&BuffF[1],L"true")==0? TRUE:FALSE);//grobal.


    WCHAR BuffG[Len] = L"\0";
    BOOL G = ReadConfigFileTag(CfgName, (WCHAR[])L"TextFile", BuffG, Len);
    TailCutter(BuffG, Len);
    lstrcpy(MessName, &BuffG[1]);//grobal.


    return A and B and C and D and E and F and G;
}

BOOL TailCutter(WCHAR Buff[], UINT Len) {
    INT i = 0;
    for (i = 0; i < Len; i++) {
        if (Buff[i] == L'\n') { break; }
        if (Buff[i] == L'\r') { break; }
        if (Buff[i] == L'\0') { break; }
    }
    
    Buff[i] = L'\0';

    return TRUE;
}
 

BOOL ReadConfigFileTag(WCHAR CfgName[],WCHAR TagName[], WCHAR Buf[], UINT Size)//this function is a writable the grobal variables from a configuration file.
{
    HANDLE hFile=NULL;
    hFile = CreateFileW(CfgName, GENERIC_READ, FILE_SHARE_READ,NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}
    const INT Len = 32536;
    WCHAR BUFFA[Len+2] = L"\0";
    DWORD Readed = -1;

    ReadFile(hFile, BUFFA, sizeof(BUFFA)-1, &Readed, NULL);
    WCHAR BUFF[Len + 2] = L"";

   // for (INT i = 0; i < Len; i++) {
   //     mbtowc(&BUFF[i], (char*)&BUFFA[i], Len + 2);
   // }

    MultiByteToWideChar(CP_ACP, MB_COMPOSITE, (LPCCH)BUFFA, Len, BUFF, Len);


    INT I = 0;
    DWORD L=Len;
    do {
        for (I; I < L; I++) {
            if (TagName[0] == BUFF[I]) {
                break;
            }
        }
        DWORD T = lstrlenW(TagName);
        UINT J = 0;
        for (J = 0; J < T; J++) {
            if (TagName[J] != BUFF[I + J]) {
                break;
            }
        }
        if (BUFF[I + J] == L'=') {
            for (UINT i = 0; i < Size; i++) {
                Buf[i] = BUFF[I + J + i];
                if (Buf[i] == L'\n') { goto E; }
            }
        }
        I++;
    } while (I != L);

    return FALSE;

    Label E:

    CloseHandle(hFile);
    INT i = 0;
    for (i = 0; i < Size; i++) {
        if (Buf[i] == L'\r') { break; }
        if (Buf[i] == L'\n') { break; }
        if (Buf[i] == L'\0') { break; }
    }

    //Buf[i] = L'\0';

    return TRUE;
}


//
//  関数: MyRegisterClass()
//
//  目的: ウィンドウ クラスを登録します。
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_POPUPPER001));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_POPUPPER001);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   関数: InitInstance(HINSTANCE, int)
//
//   目的: インスタンス ハンドルを保存して、メイン ウィンドウを作成します
//
//   コメント:
//
//        この関数で、グローバル変数でインスタンス ハンドルを保存し、
//        メイン プログラム ウィンドウを作成および表示します。
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // グローバル変数にインスタンス ハンドルを格納する

   WCHAR szTitleBarText[1024*8+1024]=L"\0";
   lstrcatW(szTitleBarText, TitleBarText);
   lstrcatW(szTitleBarText, L" \\ ");
   lstrcatW(szTitleBarText, szTitle);

   Offset.x = (ScreenSize.cx - WindowSize.cx) / 2;
   Offset.y = (ScreenSize.cy - WindowSize.cy) / 2;

   Offset.x -= WindowSize.cx / 4;
   Offset.y -= WindowSize.cy / 4;

   HWND hWnd = CreateWindowW(szWindowClass, szTitleBarText, WS_OVERLAPPEDWINDOW,
      Offset.x, Offset.y, WindowSize.cx, WindowSize.cy, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   TID=SetTimer(hWnd, 1, ElpasedTime, NULL);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  関数: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  目的: メイン ウィンドウのメッセージを処理します。
//
//  WM_COMMAND  - アプリケーション メニューの処理
//  WM_PAINT    - メイン ウィンドウを描画する
//  WM_DESTROY  - 中止メッセージを表示して戻る
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 選択されたメニューの解析:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
			WCHAR clientText[0x100ff] = L"\0";
            WCHAR B[128] = L"";
			lstrcatW(clientText, L"\n");
			lstrcatW(clientText, ContentText);
            lstrcatW(clientText, L"\n");
            lstrcatW(clientText, EnableCfg? L"T ":L"F ");
			lstrcatW(clientText, _itot(TimeCount,B,10));            
            
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: HDC を使用する描画コードをここに追加してください...
			DrawTextW(hdc, clientText, -1, &ps.rcPaint, DT_CENTER | DT_VCENTER | DT_WORDBREAK);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_KEYDOWN:
        if (wParam == VK_SPACE) { DestroyWindow(hWnd); }
        if (wParam == VK_ESCAPE) {KillTimer(hWnd, TID);}
        break;
	case WM_TIMER:
	{
		TimeCount++;
        if (TimeCount > TimeCountEnd) {
            PostMessage(hWnd, WM_CLOSE, 0, 0);
            break;
        }


		KillTimer(hWnd, TID);
		Offset.x = ScreenSize.cx- ScreenSize.cx/2 - WindowSize.cx / 2;
		Offset.y = ScreenSize.cy- ScreenSize.cy/2 - WindowSize.cy / 2;
		SetWindowPos(hWnd, NULL, Offset.x, Offset.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		if (Offset.x + WindowSize.cx > ScreenSize.cx ||
			Offset.y + WindowSize.cy > ScreenSize.cy)
		{
			// ウィンドウが画面外に出たら終了
			PostMessage(hWnd, WM_CLOSE, 0, 0);
		}
		else
		{
			TID = SetTimer(hWnd, 1, 1000, NULL);
		}
        InvalidateRect(hWnd, NULL, TRUE);
	}
          
	    break;
    case WM_DESTROY:
		KillTimer(hWnd, TID);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// バージョン情報ボックスのメッセージ ハンドラーです。
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
