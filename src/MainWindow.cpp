// ヘッダのインクルード
// 独自のヘッダ
#include "MainWindow.h"	// CMainWindow
#include "resource.h"	// IDM_MAINMENU

// ウィンドウクラス登録関数RegisterClass.
BOOL CMainWindow::RegisterClass(HINSTANCE hInstance) {

	// CWindow::RegisterClassでクラス名"Aoi32"を登録.
	return CWindow::RegisterClass(hInstance, _T("Aoi32"));	// 登録の結果をそのまま返す.

}

// コンストラクタCMainWindow.
CMainWindow::CMainWindow() : CWindow() {

	// メンバの初期化.
	m_pMainMenu = NULL;	// m_pMainMenuをNULLで初期化.

}

// デストラクタ~CMainWindow.
CMainWindow::~CMainWindow() {

	// メニューの後始末.
	if (m_pMainMenu != NULL) {	// m_pMainMenuがNULLでない時.
		delete m_pMainMenu;	// deleteでm_pMainMenuを破棄.
		m_pMainMenu = NULL;	// m_pMainMenuにNULLをセット.
	}

}

// ウィンドウの作成が開始された時.
int CMainWindow::OnCreate(HWND hwnd, LPCREATESTRUCT lpCreateStruct) {

	// 基底クラスのOnCreateを呼ぶ.
	int nRet = CWindow::OnCreate(hwnd, lpCreateStruct);	// CWindow::OnCreateの戻り値をnRetに格納.

	// メニューリソースを読み込んで, ウィンドウにセットする.
	m_pMainMenu = new CMenu();	// CMenuオブジェクトを作成し, m_pMainMenuに格納.
	if (m_pMainMenu->LoadMenu(lpCreateStruct->hInstance, IDM_MAINMENU)) {	// IDM_MAINMENUをロードできた場合.
		SetMenu(m_pMainMenu);	// SetMenuでm_pMainMenuをセット.
	}

	// 基底クラスの戻り値を返す.
	return nRet;	// returnでnRetを返す.

}
