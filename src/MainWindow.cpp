// ヘッダのインクルード
// 独自のヘッダ
#include "MainWindow.h"	// CMainWindow

// ウィンドウクラス登録関数RegisterClass.
BOOL CMainWindow::RegisterClass(HINSTANCE hInstance) {

	// CWindow::RegisterClassでクラス名"Aoi32"を登録.
	return CWindow::RegisterClass(hInstance, _T("Aoi32"));	// 登録の結果をそのまま返す.

}

// コンストラクタCMainWindow.
CMainWindow::CMainWindow() : CWindow() {

}

// デストラクタ~CMainWindow.
CMainWindow::~CMainWindow() {

}
